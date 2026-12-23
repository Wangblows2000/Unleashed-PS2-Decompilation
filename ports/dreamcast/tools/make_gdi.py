#!/usr/bin/env python3
"""Build a bootable Dreamcast GDI from an ELF and a data directory, deterministically and incrementally.

usage: make_gdi.py ELF DATA_DIR OUT_DIR [--title TEXT] [--exclude REL]... [--overlay DIR]... [--layout end|compact]
                   [--full] [--date YYYYMMDD] [--pool DIR]
GD-ROM layout (as used by GDIBuilder images that boot on GD-EMU/Flycast):
  track 1  data, LBA 0, 300 sectors, small ISO with README.TXT (low-density area)
  track 2  audio, 302 silent sectors at LBA 450
  track 3  data, LBA 45000..549150: IP.BIN (KOS makeip + high-density track table at 0x104) in the 16-sector
           system area, then an ISO9660 file system with absolute extents (sector N of the track = LBA 45000+N).
           --layout end (default): 1ST_READ.BIN sits at the end of the area (LBA 549000-n, as GDIBuilder does) and
           the track file is the whole area (1,032,499,200 bytes, sparse on disk).
           --layout compact: 1ST_READ.BIN follows the data and the track file ends there (smallest image; the
           distributable form).
Track-3 order: system area, PVD (16), terminator (17), L/M path tables, directories (breadth first), data files in the
order of place() (movies, music, stage music, BIN and small files, SEBANK.BIN, COLD.BIN, ONEPS2.AFS), 1ST_READ.BIN. With
--layout end the data lies against 1ST_READ.BIN at the outer edge (fastest part of a CAV disc), the unused sectors lie
between the directories and the first file. File names are ISO9660 'NAME.EXT;1'
(upper case, as dc_disc.c and the boot ROM read the primary directory); no Joliet/RockRidge.
Deterministic: fixed timestamps (--date), makeip -d, sorted names, no host data in the image. Same inputs give
the same image bytes whether built from scratch or updated.
Incremental: OUT_DIR/.make_gdi_state.json records each extent (lba, size, source identity = size/mtime/inode,
SHA-1 for 1ST_READ.BIN). A rerun rewrites only metadata sectors that differ, files whose extent or identity
changed, and zero-fills sectors that are no longer used. The state file is removed before the track is touched
and written after it is complete, so an interrupted run forces a full rebuild. --full forces one.
The state also records the track's own identity (inode, device, mtime, size): a track changed, copied or hard-linked
behind make_gdi's back (nlink > 1: a snapshot shares the inode) is never trusted or written in place.
Donor pool (--pool, default <port>/build-gdipool; tools/gdi_retire.sh moves retired images there): with no usable
track in OUT_DIR, a retired image whose extents already hold at least half of the new bytes is moved in (rename, same
file system) and updated incrementally (b51/b53 lead builds: 45-50 s full writes of ~475 MB). Images open in any
process are skipped; the pool keeps the newest POOL_KEEP. Without a donor the full write goes to a new inode
(track03.bin.tmp, then rename), so an emulator or snapshot holding the old one is never truncated under it.
Data files are read in place from DATA_DIR (no temporary copy); --exclude REL (repeatable) skips a subtree,
e.g. --exclude PS2_MOV for development images. --overlay DIR (repeatable) merges another tree, read in place the
same way, onto the DATA_DIR file system (--exclude applies to DATA_DIR only; a file present in both is an error),
e.g. the dummy movies of development images (assets/tools/make_dummy_movies.py) in place of the excluded PS2_MOV.
"""
import hashlib, json, os, struct, subprocess, sys, tempfile

GD_START, GD_END = 45000, 549150
SEC = 2048
KOS = os.environ.get('KOS_BASE', '/opt/toolchains/kos')
OBJCOPY = '/opt/toolchains/sh-elf/bin/sh-elf-objcopy'
BOOT = '1ST_READ.BIN'
# Data placement. A running stage reads four things in turn: code pages (COLD.BIN, BIN/*.SH4), game data (ONEPS2.AFS),
# sound banks (SEBANK.BIN) and the stage music stream; almost every one of these reads is a seek (~70 ms + 130 ms x
# sqrt(distance / 360,000 sectors), docs/GDROM.md "I/O accounting"), so these files are neighbours and the movies (hundreds
# of MB in a release image, played alone) lie before all of them. ONEPS2.AFS itself starts with the entries every stage
# load reads (assets/tools/build_dc_afs.py --order).
TAIL = ['SEBANK.BIN', 'COLD.BIN', 'ONEPS2.AFS']
def group(p):
    """placement rank of file p (path tuple); a higher rank lies nearer to ONEPS2.AFS"""
    if len(p) == 1 and p[0] in TAIL: return 4 + TAIL.index(p[0])
    if p[0] == 'PS2_MOV': return 0
    if p[0] == 'ADX': return 2 if len(p) > 1 and p[1].startswith('STG_') else 1
    return 3
# Groups whose size changes with every link (BIN/*.SH4, COLD.BIN) take a multiple of SLOT sectors (the free sectors lie
# before them), 1ST_READ.BIN a multiple of SLOT_BOOT, so a new link does not move the hundreds of MB placed before them.
SLOT, SLOT_BOOT = 512, 1024
def place(sizes, end):
    """sizes {path: bytes} -> {path: sector}, the files packed in group order against sector `end`"""
    pos, cur = {}, end
    for g in sorted({group(p) for p in sizes}, reverse=True):
        fs = sorted(p for p in sizes if group(p) == g)
        n = sum(nsec(sizes[p]) for p in fs)
        cur -= n if g not in (3, 5) else (n + SLOT - 1) // SLOT * SLOT
        at = cur if g not in (3, 5) else cur + -n % SLOT
        for p in fs: pos[p] = at; at += nsec(sizes[p])
    return pos, cur
STATE = '.make_gdi_state.json'
STATE_VER = 2
POOL_KEEP = 4
POOL_MIN = 0.5   # a donor must already hold this share of the new track's file bytes (else a full write is cheaper)
DCHARS = set(b'ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_')

def both16(v): return struct.pack('<H', v) + struct.pack('>H', v)
def both32(v): return struct.pack('<I', v) + struct.pack('>I', v)
def nsec(n): return (n + SEC - 1) // SEC
def pad(s, n): return s.encode('ascii')[:n].ljust(n, b' ')

def iptoc(ip):
    ip = bytearray(ip)
    for t in range(97):
        ip[0x104 + 4 * t:0x108 + 4 * t] = (struct.pack('<I', GD_START + 150)[:3] + b'\x41') if t == 0 else b'\xff' * 4
    return bytes(ip)

def check_name(n, is_dir):
    base, dot, ext = n.partition('.')
    ok = n == n.upper() and base and all(c in DCHARS for c in base.encode()) and all(c in DCHARS for c in ext.encode()) \
        and len(base) + len(ext) <= 30 and not (is_dir and dot)
    if not ok: sys.exit(f'make_gdi: name not ISO9660-safe: {n!r}')

class Iso:
    """Deterministic ISO9660 image description: metadata bytes + file extents (LBAs absolute = base + sector)."""
    def __init__(self, base, date):
        self.base = base
        y, mo, d = int(date[:4]), int(date[4:6]), int(date[6:8])
        self.rdate = bytes([y - 1900, mo, d, 0, 0, 0, 0])
        self.vdate = ('%04d%02d%02d00000000' % (y, mo, d)).encode() + b'\0'

    def build(self, tree, sizes, volid, sys_area=b'', boot=None, vol_end=None):
        """tree: {dir_path_tuple: (subdirs[], files[])}; sizes: {path_tuple: bytes} of the data files; boot: (path, size),
        placed after them. vol_end: the boot file ends 150 sectors before sector vol_end and the data lies against it;
        None: data right after the directories, boot file next. Returns (meta, extents, vol, sectors used)."""
        dirs = []                                   # BFS order, children sorted (path table order)
        q = [()]
        while q:
            d = q.pop(0); dirs.append(d)
            q += [d + (s,) for s in sorted(tree[d][0])]
        if max(len(d) for d in dirs) > 7: sys.exit('make_gdi: directory depth > 8')
        dnum = {d: i + 1 for i, d in enumerate(dirs)}
        def pt_entry(d, be):
            name = d[-1].encode() if d else b'\0'
            par = dnum[d[:-1]] if d else 1
            e = bytes([len(name), 0]) + struct.pack('>I' if be else '<I', self.base + dloc[d]) + \
                struct.pack('>H' if be else '<H', par) + name
            return e + b'\0' * (len(e) & 1)
        def recs(d):                                # directory record list (name bytes, is_dir, child key)
            subs, fls = tree[d]
            ent = [(s.encode(), True, d + (s,)) for s in subs] + [((f + ('' if '.' in f else '.') + ';1').encode(), False, d + (f,)) for f in fls]
            key = lambda e: (e[0].split(b';')[0].partition(b'.')[0], e[0].split(b';')[0].partition(b'.')[2])
            return sorted(ent, key=key)
        def dsize(d):                               # sectors needed by directory d
            used, secs = 68, 1                       # '.' and '..' (34 bytes each)
            for name, _, _ in recs(d):
                ln = 33 + len(name) + (1 - len(name) & 1)
                if used + ln > SEC: secs += 1; used = 0
                used += ln
            return secs
        dloc = {d: 0 for d in dirs}
        pt_size = sum(len(pt_entry(d, False)) for d in dirs)
        pts = nsec(pt_size)
        lpt, mpt = 18, 18 + pts
        cur = mpt + pts
        dlen = {}
        for d in dirs:
            dloc[d] = cur; dlen[d] = dsize(d); cur += dlen[d]
        meta_end = cur
        ext = {}
        bsec = nsec(boot[1]) if boot else 0
        if vol_end is not None:
            pos, first = place(sizes, vol_end - 150 - (bsec + SLOT_BOOT - 1) // SLOT_BOOT * SLOT_BOOT)
            if first < meta_end: sys.exit('make_gdi: data does not fit the high-density area')
            blba, vol = vol_end - 150 - bsec, vol_end       # last sector of the boot file: LBA 549000
        else:
            pos, first = place(sizes, 0)
            blba = meta_end - first; pos = {p: q + blba for p, q in pos.items()}; vol = blba + bsec
        for p, size in sizes.items(): ext[p] = (pos[p], size)
        if boot: ext[boot[0]] = (blba, boot[1])
        total = meta_end + sum(nsec(z) for _, z in ext.values())
        def drec(name, lba, size, isdir):
            ln = 33 + len(name) + (1 - len(name) & 1)
            r = bytes([ln, 0]) + both32(self.base + lba) + both32(size) + self.rdate + bytes([2 if isdir else 0, 0, 0]) + \
                both16(1) + bytes([len(name)]) + name
            return r + b'\0' * (ln - len(r))
        meta = bytearray(meta_end * SEC)
        meta[:len(sys_area)] = sys_area
        for d in dirs:
            par = d[:-1] if d else ()
            out = [drec(b'\0', dloc[d], dlen[d] * SEC, True), drec(b'\1', dloc[par], dlen[par] * SEC, True)]
            for name, isdir, key in recs(d):
                if isdir: out.append(drec(name, dloc[key], dlen[key] * SEC, True))
                else: out.append(drec(name, ext[key][0], ext[key][1], False))
            o = dloc[d] * SEC; used = 0
            for r in out:
                if used + len(r) > SEC: o += SEC - used; used = 0
                meta[o:o + len(r)] = r; o += len(r); used += len(r)
        lt = b''.join(pt_entry(d, False) for d in dirs); mt = b''.join(pt_entry(d, True) for d in dirs)
        meta[lpt * SEC:lpt * SEC + len(lt)] = lt; meta[mpt * SEC:mpt * SEC + len(mt)] = mt
        pvd = bytearray(SEC)
        pvd[0:8] = b'\x01CD001\x01\x00'
        pvd[8:40] = pad('SEGA SEGAKATANA', 32); pvd[40:72] = pad(volid, 32)
        pvd[80:88] = both32(vol); pvd[120:124] = both16(1); pvd[124:128] = both16(1); pvd[128:132] = both16(SEC)
        pvd[132:140] = both32(pt_size); pvd[140:144] = struct.pack('<I', self.base + lpt)
        pvd[148:152] = struct.pack('>I', self.base + mpt)
        pvd[156:190] = drec(b'\0', dloc[()], dlen[()] * SEC, True)
        pvd[190:318] = pad('', 128); pvd[318:446] = pad('', 128); pvd[446:574] = pad('', 128)
        pvd[574:702] = pad('SONIC UNLEASHED DREAMCAST PORT', 128)
        pvd[702:813] = pad('', 111)
        pvd[813:830] = self.vdate; pvd[830:847] = self.vdate; pvd[847:864] = b'0' * 16 + b'\0'; pvd[864:881] = b'0' * 16 + b'\0'
        pvd[881] = 1
        meta[16 * SEC:17 * SEC] = pvd
        meta[17 * SEC:17 * SEC + 7] = b'\xffCD001\x01'
        return bytes(meta), ext, vol, total

def scan(data, excludes):
    """-> tree {dir tuple: (subdirs, files)}, files {path tuple: abs path}"""
    tree, files = {(): ([], [])}, {}
    if data and os.path.isdir(data):
        for dp, dn, fn in os.walk(data):
            rel = os.path.relpath(dp, data); key = () if rel == '.' else tuple(rel.split(os.sep))
            dn[:] = sorted(x for x in dn if '/'.join(key + (x,)).upper() not in excludes)
            for x in dn:
                check_name(x, True); tree[key][0].append(x); tree[key + (x,)] = ([], [])
            for x in sorted(fn):
                if '/'.join(key + (x,)).upper() in excludes: continue
                check_name(x, False); tree[key][1].append(x); files[key + (x,)] = os.path.join(dp, x)
    return tree, files

def merge(tree, files, ov):
    """add overlay tree ov (scan result) to tree/files; a file in both is an error"""
    t2, f2 = ov
    for key in sorted(t2, key=len):
        if key and key not in tree:
            tree[key[:-1]][0].append(key[-1]); tree[key] = ([], [])
    for p in sorted(f2):
        if p in files: sys.exit(f'make_gdi: {"/".join(p)} is in DATA_DIR and in an --overlay tree')
        files[p] = f2[p]; tree[p[:-1]][1].append(p[-1])

def check_hashes(paths):
    """dc_disc.c finds a file by the 32-bit FNV-1a hash of its upper-case path and refuses to boot when two are equal"""
    seen = {}
    for p in paths:
        h = 2166136261
        for c in '/'.join(p).upper().encode(): h = (h ^ c) * 16777619 & 0xFFFFFFFF
        if h in seen: sys.exit(f'make_gdi: {"/".join(p)} and {"/".join(seen[h])} have the same path hash {h:08x} (dc_disc.c files_load): rename one')
        seen[h] = p

def ident(p):
    st = os.stat(p); return [st.st_size, st.st_mtime_ns, st.st_ino, st.st_dev]

def copy_into(fo, src, lba_rel, size):
    """Write src at sector lba_rel of fo, zero the tail of its last sector."""
    off = lba_rel * SEC
    with open(src, 'rb') as fi:
        done = 0
        while done < size:
            n = os.copy_file_range(fi.fileno(), fo.fileno(), size - done, done, off + done)
            if n <= 0: break
            done += n
        if done < size:                     # fallback (cross-device / unsupported)
            fi.seek(done); fo.seek(off + done)
            while done < size:
                b = fi.read(min(8 << 20, size - done))
                if not b: sys.exit(f'make_gdi: {src} shrank while copying')
                fo.write(b); done += len(b)
    tail = -size % SEC
    if tail: fo.seek(off + size); fo.write(b'\0' * tail)

def zero(fo, lo, hi, length):
    """Zero sectors [lo, hi) that lie inside the current file length."""
    hi = min(hi, nsec(length))
    z = b'\0' * (SEC * 512)
    fo.seek(lo * SEC)
    while lo < hi:
        k = min(512, hi - lo); fo.write(z[:k * SEC]); lo += k

def tident(path):
    st = os.stat(path); return [st.st_ino, st.st_dev, st.st_mtime_ns, st.st_size]

def trusted_state(path):
    """The recorded state of track `path` if it still describes the file: valid, same identity, not hard-linked."""
    sp = os.path.join(os.path.dirname(path), STATE + '.' + os.path.basename(path))
    try:
        st = json.load(open(sp)); t = os.stat(path)
        if t.st_nlink != 1 or t.st_size != st['length']: return None
        if st.get('v') == STATE_VER and st.get('track') == tident(path): return st
        if st.get('v') == 1: return st   # written before identities were recorded: accepted once
    except (OSError, ValueError, KeyError, TypeError): pass
    return None

def open_files():
    """(dev, ino) of every file some process holds open or mapped (the ones this user can see)."""
    held = set()
    for pid in os.listdir('/proc'):
        if not pid.isdigit(): continue
        try:
            for fd in os.listdir(f'/proc/{pid}/fd'):
                try: st = os.stat(f'/proc/{pid}/fd/{fd}'); held.add((st.st_dev, st.st_ino))
                except OSError: pass
            for l in open(f'/proc/{pid}/maps'):
                p = l.split()
                if len(p) >= 6 and p[4] != '0':
                    ma, mi = p[3].split(':'); held.add((os.makedev(int(ma, 16), int(mi, 16)), int(p[4])))
        except OSError: pass
    return held

def take_donor(path, items, pool):
    """Move the best retired image of `pool` to `path`; returns its state, or None (then: full write)."""
    import fcntl, shutil
    if not pool or not os.path.isdir(pool): return None
    with open(os.path.join(pool, '.lock'), 'w') as lk:
        fcntl.flock(lk, fcntl.LOCK_EX)
        ents = sorted((e for e in os.listdir(pool) if not e.startswith('.')), reverse=True)   # newest first (gdi_retire.sh)
        held = None; best = (0, None, None)
        total = sum(size for _, size, _, _ in items.values()) or 1
        for e in ents[:POOL_KEEP]:
            t = os.path.join(pool, e, 'track03.bin'); st = trusted_state(t) if os.path.isfile(t) else None
            if st is None or st.get('v') != STATE_VER: continue
            if held is None: held = open_files()
            ti = os.stat(t)
            if (ti.st_dev, ti.st_ino) in held: continue   # an emulator / tool is reading it
            same = sum(size for k, (lba, size, idn, _) in items.items() if st['items'].get(k) == [lba, size, idn])
            if same > best[0]: best = (same, e, st)
        same, e, st = best
        if e is not None and same >= POOL_MIN * total:
            os.replace(os.path.join(pool, e, 'track03.bin'), path)
            shutil.rmtree(os.path.join(pool, e), ignore_errors=True)
            print(f'make_gdi: donor {e} ({same / 1e6:.1f} of {total / 1e6:.1f} MB in place)')
        else: st = None
        for x in sorted((x for x in os.listdir(pool) if not x.startswith('.')), reverse=True)[POOL_KEEP:]:
            shutil.rmtree(os.path.join(pool, x), ignore_errors=True)
        return st

def build_track(path, meta, items, length, full, pool=None):
    """items: {key: (lba_rel, size, ident, src)}; writes only what differs from the recorded state."""
    sp = os.path.join(os.path.dirname(path), STATE + '.' + os.path.basename(path))
    old = None if full or not os.path.exists(path) else trusted_state(path)
    if os.path.exists(sp): os.unlink(sp)
    if old is None and not full: old = take_donor(path, items, pool)
    written = 0
    if old is None:   # a new inode: a hard-linked snapshot or a running emulator keeps the old track intact
        with open(path + '.tmp', 'wb') as fo:
            fo.write(meta); written += len(meta)
            for k, (lba, size, idn, src) in sorted(items.items(), key=lambda kv: kv[1][0]):
                copy_into(fo, src, lba, size); written += size
            fo.truncate(length * SEC)
        os.replace(path + '.tmp', path)
    else:
        with open(path, 'r+b') as fo:
            om = nsec(len(meta))
            fo.seek(0); cur = fo.read(len(meta))
            if cur != meta:
                for s in range(om):     # rewrite only differing metadata sectors
                    if cur[s * SEC:(s + 1) * SEC] != meta[s * SEC:(s + 1) * SEC]:
                        fo.seek(s * SEC); fo.write(meta[s * SEC:(s + 1) * SEC]); written += SEC
            if length * SEC != old['length']: fo.truncate(length * SEC)
            new_occ = [(0, om)] + [(lba, lba + nsec(size)) for lba, size, _, _ in items.values()]
            for k, (lba, size, idn, src) in items.items():
                o = old['items'].get(k)
                if o and o[0] == lba and o[1] == size and o[2] == idn: continue
                copy_into(fo, src, lba, size); written += size
            # zero sectors that were used before (old metadata or extents) and are free now
            old_occ = [(0, old['meta'])] + [(o[0], o[0] + nsec(o[1])) for o in old['items'].values()]
            new_occ.sort()
            for lo, hi in sorted(old_occ):
                for nlo, nhi in new_occ:
                    if nhi <= lo or nlo >= hi: continue
                    if nlo > lo: zero(fo, lo, nlo, length * SEC); written += (nlo - lo) * SEC
                    lo = max(lo, nhi)
                    if lo >= hi: break
                if lo < hi: zero(fo, lo, hi, length * SEC); written += (hi - lo) * SEC
    st = {'v': STATE_VER, 'length': length * SEC, 'meta': nsec(len(meta)), 'track': tident(path),
          'items': {k: [lba, size, idn] for k, (lba, size, idn, _) in items.items()}}
    with open(sp + '.tmp', 'w') as f: json.dump(st, f)
    os.replace(sp + '.tmp', sp)
    return written, old is None

def put_if_changed(path, data):
    if os.path.exists(path) and os.path.getsize(path) == len(data) and open(path, 'rb').read() == data: return False
    with open(path + '.tmp', 'wb') as f: f.write(data)
    os.replace(path + '.tmp', path); return True

def main(a):
    if len(a) < 3: sys.exit(__doc__)
    elf, data, out = a[:3]
    opt = lambda k, d=None: a[a.index(k) + 1] if k in a else d
    title = opt('--title', 'SONIC UNLEASHED DC'); layout = opt('--layout', 'end'); date = opt('--date', '20261207')
    excludes = {a[i + 1].strip('/').upper() for i, x in enumerate(a) if x == '--exclude'}
    full = '--full' in a
    pool = opt('--pool', os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), 'build-gdipool'))
    if layout not in ('end', 'compact'): sys.exit('make_gdi: --layout end|compact')
    os.makedirs(out, exist_ok=True)
    # boot file + IP.BIN (both small; regenerated every run, written into the track only when changed)
    boot = os.path.join(out, BOOT)
    subprocess.run([OBJCOPY, '-O', 'binary', '-R', '.stack', '-R', '.cold', elf, boot + '.tmp'], check=True)   # .cold -> COLD.BIN (Makefile COLD=1)
    os.replace(boot + '.tmp', boot)
    bh = hashlib.sha1(open(boot, 'rb').read()).hexdigest()
    with tempfile.TemporaryDirectory(dir=out) as tmp:
        ip = os.path.join(tmp, 'IP.BIN')
        subprocess.run([os.path.join(KOS, 'utils/makeip/makeip'), '-f', '-g', title[:128], '-c', 'UNLEASHED-DC', '-d', date,
                        '-i', 'GD-ROM1/1', ip], check=True, capture_output=True)
        ipd = open(ip, 'rb').read()
    assert len(ipd) == 32768 and ipd.startswith(b'SEGA SEGAKATANA'), 'bad IP.BIN'
    tree, files = scan(data, excludes)
    for ov in [a[i + 1] for i, x in enumerate(a) if x == '--overlay']:
        if not os.path.isdir(ov): sys.exit(f'make_gdi: --overlay {ov}: not a directory')
        merge(tree, files, scan(ov, set()))
    if (BOOT,) in files: sys.exit('make_gdi: DATA_DIR must not contain 1ST_READ.BIN')
    tree[()][1].append(BOOT)
    check_hashes(list(files) + [(BOOT,)])
    bsize = os.path.getsize(boot)
    iso = Iso(GD_START, date)
    meta, ext, vol, used = iso.build(tree, {p: os.path.getsize(files[p]) for p in files}, 'UNLEASHED_DC', iptoc(ipd),
                                     ((BOOT,), bsize), GD_END - GD_START if layout == 'end' else None)
    items = {'/'.join(p): (ext[p][0], ext[p][1], ident(files[p]), files[p]) for p in files}
    items[BOOT] = (ext[(BOOT,)][0], bsize, bh, boot)
    t3 = os.path.join(out, 'track03.bin')
    w3, fresh = build_track(t3, meta, items, vol, full, pool)
    # track 1: low-density ISO (fixed content), track 2: silent audio, .gdi table
    low = Iso(0, date)
    readme = b'Sonic Unleashed Dreamcast port GD-ROM image\n'
    lm, lext, lvol, _ = low.build({(): ([], ['README.TXT'])}, {('README.TXT',): len(readme)}, 'UNLEASHED_DC')
    t1 = bytearray(max(lvol, 300) * SEC); t1[:len(lm)] = lm
    lba = lext[('README.TXT',)][0]; t1[lba * SEC:lba * SEC + len(readme)] = readme
    put_if_changed(os.path.join(out, 'track01.bin'), bytes(t1))
    put_if_changed(os.path.join(out, 'track02.raw'), b'\0' * 2352 * 302)
    ls = len(t1) // SEC
    put_if_changed(os.path.join(out, 'disc.gdi'),
                   ('3\n1 0 4 2048 track01.bin 0\n2 %d 0 2352 track02.raw 0\n3 %d 4 2048 track03.bin 0\n' % (ls + 150, GD_START)).encode())
    print('GDI %s (%s layout, %s): track03 %d sectors used (%.1f MB data + %.1f MB 1ST_READ.BIN), file %.1f MB; wrote %.1f MB'
          % (out, layout, 'full write' if fresh else 'incremental', used, (used * SEC - bsize) / 1e6, bsize / 1e6,
             vol * SEC / 1e6, w3 / 1e6))

if __name__ == '__main__':
    main(sys.argv[1:])
