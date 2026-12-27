#!/usr/bin/env python3
"""Build the Dreamcast ONEPS2.AFS: original ids, one. containers rebuilt with converted leaves.

usage: build_dc_afs.py ASSETS_DIR OUT.AFS [--jobs N] [--no-cache] [--dedupe] [--plugin FILE.py]...
                       [--leaf-share MIN_BYTES] [--min-unit BYTES]
- Every kept AFS entry's one. container is rebuilt recursively with the same entry names and order.
  Leaves are copied unchanged unless a --plugin converts them. The Makefile chain (fixed order):
  assets/tools/pvrtex/afs_plugin.py (.svr, .nep -> PVN1 native PVR leaves, parsed by the ORIGINAL texture code,
  bound by src/pvr; docs/PVR.md) then assets/tools/buttons/afs_plugin.py (LAST: substitutes the Dreamcast prompt
  .svr/.fco and passes a substituted .svr on to the pvrtex converter; docs/BUTTONS.md). Without plugins the
  ORIGINAL texture code parses the .svr files (sizes, GS upload packets) and
  dc_gs_pvr converts the GS uploads to PVR textures. DC_AFS_TEX=dt replaces *.svr leaves by
  converted/tex/<sha1(svr)>.dt (pvrtex .DT, VQ) - only valid once the SVR loader is hooked to bind .DT data;
  with the original parser it reads VQ bytes as SVR headers (wrong sizes -> heap overrun, 2026-12-07). Entry data is 32-byte aligned inside containers (DMA friendly).
- Language variants (afs_langremap.csv = the remap tables func_000FE1E0 searches: base id -> lang 1 English,
  3 FR, 4 DE, 5 IT, 6 ES; language 0 and ids missing from a table keep the base id): the BASE ids hold the JAPANESE
  data (kana/kanji glyph atlases, ruby runs in their .fco; e.g. id 30 info_text vs its lang-1 id 4224), the lang-1
  targets the English data. Only the English set is stored: a base id with a lang-1 target and every FR/DE/IT/ES
  target of that base alias the English entry (a base without a lang-1 target keeps its own data), so every id
  func_000FE1E0 can return resolves to stored English data (assets/tools/check_langalias.py).
- Entries whose rebuilt bytes equal an earlier stored entry are not stored twice either: their table entry
  points at the earlier copy (same offset and size; --dedupe enables). The game sees identical bytes.
- Codec (b190): every stream is LZ4 sequences without an entropy stage (dczcodec.py lz_compress = the COLD.BIN page
  packer's parsers; runtime decoder src/platform/dc_lzs.c, which also verifies every stream at build time). The entry
  tags are 'DCZ3' (layout of 'DCZ1') and 'DCZ4' (layout of 'DCZ2'); the reader still accepts the raw-DEFLATE tags
  'DCZ1' / 'DCZ2' of older discs. Below, "DCZ1" / "DCZ2" / "inflate" describe the layouts, which did not change.
  Audit 2026-12-20 (kept; the b189 laptop AFS, zlib 9, transcoded stream by stream by tests/gdrom/afs_lz_transcode.py
  with this encoder and rule): size 146.6 MiB vs 120.8 MiB DEFLATE (+21%; 681 MB in the 2008 stored entries, 484 MB
  of distinct stream data); MOVIES=1 disc 715 MB of the 1 GiB GDI cap (disc_budget.py). SH-4 decode from RAM, 96 real
  streams, 4.1 MB out (tests/gdrom/lzbench.c, Flycast, EMULATOR: no cache model): inflate 14.5 MB/s; LZ 29.5 MB/s
  (b190 decoder, 0.49x the inflate time), 35.5 MB/s with the fast-path decoder (0.41x; 0.38-0.44 in every
  deflate-ratio class, 0.22 for streams DEFLATE barely compresses). Reader (make -f tests/gdrom/Makefile hostab): all 4783 ids byte-exact vs the
  DEFLATE AFS (afs_equiv), whole + head + partial ADXF reads and 32610 dc_vmem page re-reads (refill_page) identical.
  Encoder cost (paid once per stream, afs_cache): ~2.3 MB/s per job on the laptop since 2026-12-20 (assets/tools/dclz.c,
  same bytes as before; was ~0.4): the 484 MB of distinct streams take ~4 min of CPU, ~2 min with --jobs 2.
- Each stored entry is compressed when that is smaller: 'DCZ1', u32 raw size, u32 compressed
  size, u32 0, then the stream (entries of <= CHUNK = 64 KiB). A larger entry is 'DCZ2' (below) whose streams each
  inflate to <= CHUNK bytes: inline runs are cut at entry offsets k * CHUNK, shared units at unit offsets k * CHUNK, so
  the segment table is a chunk index: a dropped 64 KiB RAM page is re-read by inflating only the (1-3) streams that
  overlap it (src/platform/cri_adxf_dc.c adxf_refill; docs/MEMORY_FIT.md 19.2), and the whole-entry read walks them. src/platform/cri_adxf_dc.c inflates transparently, so the game still sees the
  original container bytes and sizes. DEFLATE history (DCZ1/DCZ2): zlib 9 was the
  encoder; 7-Zip -mx9 was ~4-5% smaller but its many small blocks inflated 19% slower on the SH-4; removed 2026-12-13.
- Leaf converters (build time only; the game must still parse the result through its original calls): --plugin
  FILE.py (repeatable) defines CONVERTERS = {'.ext': ('tag-vN', fn)}; fn(leaf_bytes, name) returns the converted leaf
  (kept under the same name in the same container) or None to keep the original. Results are cached per converter
  tag and input SHA-1 in converted/leaf_cache/<tag>/, so changing one converter (new tag) reconverts only its leaf
  class; entries whose rebuilt bytes did not change come from the entry cache. Coverage per leaf extension (leaves
  found, converted, bytes in/out, converter) is written to converted/afs_coverage.csv on every run. A later plugin
  may chain an earlier one: plugins are loaded in command-line order into this module's CONVERTERS, which a plugin
  module can read as sys.modules['__main__'].CONVERTERS while it loads (load_plugins).
- --leaf-share MIN (implies --dedupe): leaves (with their 32-byte container pad) that occur more than once among the
  stored entries are stored once. Units are grouped by the exact set of entries that contain them; a group is shared
  when its estimated compressed size (= bytes saved per extra disc read) >= MIN, else its copies stay inline; repeats
  inside one entry are always shared (no extra read). --min-unit (default 2048) skips smaller leaves. An entry that
  references shared units is 'DCZ2': {'DCZ2', u32 raw size, u32 nseg, u32 hdr bytes = 16 + 16 * nseg} then nseg
  segments {u32 out_off, u32 raw_len, u32 src, u32 zlen} sorted by src (absolute byte offset of the segment's
  stream in the AFS file), then its own inline streams. Together the segments tile [0, raw size) exactly;
  each stream inflates to raw_len (<= CHUNK) bytes at out_off. A group's streams sit contiguously right after the inline
  streams of its first placed entry (the owner; its AFS extent covers them), so the owner reads one sequential span and
  every other entry one extra span per group (a seek: 70-200 ms on a GD-ROM). The inflated bytes equal the DCZ1/raw
  entry exactly (afs_equiv.c). The Makefile's MIN (4 MiB since 2026-12-20, was 64 KiB) shares no cross-entry group of
  the current AFS: +58 MB of disc for 300 fewer extra spans (Makefile AFS_FLAGS).
- Split leaves (a plugin's SPLIT = {'.ext': fn}; fn(converted_leaf, name) -> (leaf', key, [(off, len)]) or None): part
  of a leaf moves to a separate disc pack and the leaf keeps its size with a stub in its place (SE banks:
  src/aica/tools/afs_plugin_aica.py, wave data -> SEBANK.BIN). The (off, len) ranges are bytes the game never reads:
  every entry holding one is 'DCZ2' with a SKIP segment {out_off, raw_len, src 0xFFFFFFFF, zlen 0} per range, which
  the reader (src/platform/cri_adxf_dc.c) does not write at all (demand-backed RAM pages stay unbacked); their
  logical content is the zeros of leaf'. A skip range is never part of a shared unit. Runs after the (cached)
  converters on every build; the plugin's PACK(keys, out_dir) then writes the pack from exactly the keys
  stored, its parts in the order of the keys (first use in the placement order below).
- Placement: ids keep their table rows; the data lies in the order of ASSETS_DIR/afs_order.txt (entries every stage load
  reads, then each stage's own in load order; tests/gdrom/afs_order.py), then the unlisted entries by id. A load then reads
  forward over neighbours instead of jumping over the whole AFS (a seek costs ~70 ms + 130 ms x sqrt(distance / 360,000 sectors)).
- Parallel (--jobs, default 4) and cached: compressed entries are kept in converted/afs_cache/<sha1 of the
  rebuilt entry + encoder tag>.z, so a rerun only compresses entries whose bytes changed. Output is identical
  for any job count and with or without the cache.
"""
import csv, hashlib, multiprocessing, os, struct, sys, zlib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from dczcodec import lz_compress

def u32(b, o): return struct.unpack_from('<I', b, o)[0]

def parse_one(buf):
    if buf[:4] != b'one.' or len(buf) < 8: return None
    n = u32(buf, 4)
    if n == 0 or 8 + n * 64 > len(buf): return None
    ents = []
    for i in range(n):
        e = 8 + i * 64
        raw = buf[e:e + 56]; off, size = u32(buf, e + 56), u32(buf, e + 60)
        if not raw.split(b'\0')[0] or off + size > len(buf): return None
        ents.append((raw, off, size))
    return ents

STATS = {'svr': 0, 'svr_in': 0, 'svr_out': 0, 'missing_dt': 0}
CONVERTERS = {}        # '.ext' -> (tag, fn), from --plugin files
SPLITS = {}            # '.ext' -> fn(leaf, name) -> (leaf', key, [(off, len)]) or None, from --plugin files
PACKS = []             # fn(keys, out_dir): writes a plugin's disc pack after the AFS
SKIP_SRC = 0xFFFFFFFF  # DCZ2 segment src of a SKIP segment (zlen 0): the reader writes nothing at out_off
LEAF_CACHE = None      # converted/leaf_cache
COV = {}               # '.ext' -> [leaves, bytes_in, converted, conv_bytes_in, bytes_out]

def convert_leaf(ext, name, sub):
    tag, fn = CONVERTERS[ext]
    key = hashlib.sha1(sub).hexdigest()
    cp = os.path.join(LEAF_CACHE, tag, key[:2], key) if LEAF_CACHE else None
    if cp and os.path.exists(cp):
        r = open(cp, 'rb').read()
        return None if r == b'KEEP' else r
    r = fn(sub, name)
    if cp:
        os.makedirs(os.path.dirname(cp), exist_ok=True)
        open(cp + '.%d.tmp' % os.getpid(), 'wb').write(b'KEEP' if r is None else r)
        os.replace(cp + '.%d.tmp' % os.getpid(), cp)
    return r

def rebuild(buf, texdir):
    return rebuild_ex(buf, texdir)[0]

def rebuild_ex(buf, texdir):
    """-> (rebuilt container, skip ranges [(off, len)] in it, split keys in container order (dict)); see SPLITS."""
    ents = parse_one(buf)
    if ents is None: return buf, [], {}
    out, keys = [], {}
    for raw, off, size in ents:
        sub = buf[off:off + size]
        name = raw.split(b'\0')[0].decode('ascii', 'replace')
        if parse_one(sub) is not None:
            sub, sk, ks = rebuild_ex(sub, texdir); out.append((raw, sub, sk)); keys |= ks; continue
        ext = os.path.splitext(name.lower())[1] or '(none)'
        c = COV.setdefault(ext, [0, 0, 0, 0, 0]); c[0] += 1; c[1] += len(sub); n_in = len(sub); done = False
        if ext in CONVERTERS:
            r = convert_leaf(ext, name, sub)
            if r is not None: sub = r; done = True
        elif name.lower().endswith('.svr') and os.environ.get('DC_AFS_TEX', 'svr') == 'dt':
            dt = os.path.join(texdir, hashlib.sha1(sub).hexdigest() + '.dt')
            STATS['svr'] += 1; STATS['svr_in'] += len(sub)
            if not os.path.exists(dt):   # SVR not on disk in unpacked/ (duplicate names in one container)
                import convert_textures, tempfile
                with tempfile.NamedTemporaryFile(suffix='.svr', delete=False) as t: t.write(sub)
                convert_textures.conv((hashlib.sha1(sub).hexdigest(), t.name, dt)); os.unlink(t.name)
            if os.path.exists(dt): sub = open(dt, 'rb').read(); done = True
            else: STATS['missing_dt'] += 1
            STATS['svr_out'] += len(sub)
        if done: c[2] += 1; c[3] += n_in
        c[4] += len(sub)
        sk = []
        if ext in SPLITS:
            r = SPLITS[ext](sub, name)
            if r is not None:
                nsub, key, sk = r
                if len(nsub) != len(sub): raise RuntimeError('split changed the size of ' + name)
                sub = nsub; keys[key] = 1
        out.append((raw, sub, sk))
    hdr = 8 + 64 * len(out)
    pos = (hdr + 31) & ~31
    table, blob, skips = bytearray(b'one.' + struct.pack('<I', len(out))), bytearray(), []
    for raw, sub, sk in out:
        skips += [(pos + len(blob) + o, n) for o, n in sk]
        table += raw + struct.pack('<II', pos + len(blob), len(sub))
        # a zero-length entry keeps its own 32 zero bytes, as the original packer lays it out (e.g. stage_effect.one,
        # size 0, at 0x90660 in AFS 772 with the next entry at 0x90680): the original one. walker (func_000FD750)
        # reads the header of every *.one child whatever its size, so count 0 there, not the next entry's bytes
        # ("space   " -> 0x20202065 children -> new(0x8585916C), docs/ABI_AUDIT.md section 23)
        blob += sub + b'\0' * (-len(sub) % 32 if sub else 32)
    return bytes(table) + b'\0' * (pos - hdr) + bytes(blob), skips, keys

ENC_TAG = b'clz1-v1'    # cache key part of every compressed stream (b190: LZ4 sequences, dczcodec.lz_compress)
TAG1, TAG2 = b'DCZ3', b'DCZ4'   # single-stream entry / segment-list entry with LZ streams
def deflate(buf):       # the stream encoder (name kept from the DEFLATE days); buf <= CHUNK
    return lz_compress(buf)

def worker_state():
    """what a worker must inherit from the main process: the --plugin converters, splits and the leaf cache"""
    return sorted((k, v[0]) for k, v in CONVERTERS.items()), sorted(SPLITS), LEAF_CACHE

def Pool(jobs):
    """Worker pool that sees this process's loaded plugins (also used by pvrtex/ram_plan.py). The workers must be
    forked: Python 3.14 defaults to forkserver, whose workers re-import this module without the --plugin state, so
    every leaf was stored unconverted (Steam Deck, 2026-12-13: 0/173036 leaves converted, empty SEBANK.BIN, 204.6 vs
    116.5 MB AFS, and the GDI still validated). Checked once per pool: a mismatch is a build error."""
    p = multiprocessing.get_context('fork').Pool(jobs)
    if p.apply(worker_state) != worker_state():
        p.terminate(); raise RuntimeError('build_dc_afs: pool workers do not see the loaded --plugin converters')
    return p

def stored_bytes(buf, cache):
    """Bytes written to the AFS for one entry (DCZ1 stream or the raw entry), via the content cache."""
    key = hashlib.sha1(ENC_TAG + b'\0' + buf).hexdigest()
    cp = os.path.join(cache, key[:2], key + '.z') if cache else None
    if cp and os.path.exists(cp):
        z = open(cp, 'rb').read()
        return buf if z == b'RAW' else z
    z = deflate(buf)
    out = TAG1 + struct.pack('<III', len(buf), len(z), 0) + z if 16 + len(z) < len(buf) else buf
    if cp:
        os.makedirs(os.path.dirname(cp), exist_ok=True)
        open(cp + '.%d.tmp' % os.getpid(), 'wb').write(b'RAW' if out is buf else out)
        os.replace(cp + '.%d.tmp' % os.getpid(), cp)
    return out

def work(job):
    i, rawpath, texdir, cache, grid = job
    for k in STATS: STATS[k] = 0
    COV.clear()
    buf, skips, keys = rebuild_ex(open(rawpath, 'rb').read(), texdir)
    data = chunked(buf, cache, grid) if not skips else segments(buf, [], set(), skips, cache, grid)
    return i, len(buf), hashlib.sha1(buf).digest(), data, dict(STATS), {k: list(v) for k, v in COV.items()}, keys

def zstream(buf, cache):
    """Raw-DEFLATE stream of buf (no header), cached like stored_bytes."""
    key = hashlib.sha1(b'S' + ENC_TAG + b'\0' + buf).hexdigest()
    cp = os.path.join(cache, key[:2], key + '.s') if cache else None
    if cp and os.path.exists(cp): return open(cp, 'rb').read()
    z = deflate(buf)
    if cp:
        os.makedirs(os.path.dirname(cp), exist_ok=True)
        open(cp + '.%d.tmp' % os.getpid(), 'wb').write(z)
        os.replace(cp + '.%d.tmp' % os.getpid(), cp)
    return z

def units(buf, base=0, skips=()):
    """Leaves of a rebuilt container as (offset, length incl. 32-byte pad, sha1), in container order. A leaf holding
    the start of a skip range ends there (the skipped bytes and what follows them in the leaf stay out of the unit)."""
    ents = parse_one(buf)
    if ents is None: return []
    r = []
    for raw, off, size in ents:
        sub = buf[off:off + size]
        if parse_one(sub) is not None: r += units(sub, base + off, skips)
        else:
            n = size + (-size % 32)
            n = min([n] + [s - (base + off) for s, _ in skips if base + off <= s < base + off + n])
            if n > 0: r.append((base + off, n, hashlib.sha1(buf[off:off + n]).digest()))
    return r

def work_units(job):            # pass 1: unit list (+ zlib-1 size estimate) of units >= min_unit
    i, rawpath, texdir, min_unit = job
    buf, skips, _ = rebuild_ex(open(rawpath, 'rb').read(), texdir)
    us = [(o, n, h, len(zlib.compress(buf[o:o + n], 1))) for o, n, h in units(buf, 0, skips) if n >= min_unit]
    return i, hashlib.sha1(buf).digest(), us

SKIPSEG = 'skip'                # segs: (out_off, raw_len, z); z = inline stream bytes | SKIPSEG |
                                #   (unit out_off, stream bytes | None = piece of a shared unit owned elsewhere)
CHUNK = 65536                   # max raw bytes per stream (= dc_vmem page): a page re-read inflates <= CHUNK per segment

def pieces(a, b, grid):
    """[a, b) cut at grid + k * CHUNK -> [(off, len)], each <= CHUNK."""
    r = []
    while a < b:
        q = min(b, grid + ((a - grid) // CHUNK + 1) * CHUNK); r.append((a, q - a)); a = q
    return r

def segments(buf, refs, owned, skips, cache, grid=0):
    """DCZ2 segment list: inline streams between the marks (cut at entry offsets grid + k * CHUNK:
    where the RAM pages of the loaded file start, see GRID), the shared units (refs,
    cut at unit offsets k * CHUNK, streams only where owned) and the skip ranges (no stream; never overlap a unit,
    see units()). Every stream is independently decodable and inflates to <= CHUNK bytes."""
    marks = sorted([(o, n, 0) for o, n in refs] + [(o, n, 1) for o, n in skips])
    segs, p = [], 0
    def gap(a, b):
        for x, n in pieces(a, b, grid): segs.append((x, n, zstream(buf[x:x + n], cache)))
    for o, n, sk in marks:
        if o < p: raise RuntimeError('overlapping DCZ2 marks at %#x' % o)
        gap(p, o)
        if sk: segs.append((o, n, SKIPSEG))
        else:
            for x, k in pieces(o, o + n, o):
                segs.append((x, k, (o, zstream(buf[x:x + k], cache) if o in owned else None)))
        p = o + n
    gap(p, len(buf))
    return segs

def chunked(buf, cache, grid=0):
    """Stored form of an entry without shared units / skips: <= CHUNK -> DCZ1 or raw (stored_bytes); larger -> its
    CHUNK streams (DCZ2 written by the caller) or the raw entry when that is not smaller."""
    if len(buf) <= CHUNK: return stored_bytes(buf, cache)
    segs = segments(buf, [], set(), [], cache, grid)
    return buf if 16 + 16 * len(segs) + sum(len(z) for _, _, z in segs) >= len(buf) else segs

def dcz2_inline(pos, rawlen, segs):
    """'DCZ2' entry at AFS byte pos whose streams are all its own (no shared units): inline streams + SKIP rows."""
    nseg = len(segs); hb = 16 + 16 * nseg; cur = pos + hb; rows, inline = [], []
    for oo, ln, z in segs:
        if isinstance(z, str): rows.append((oo, ln, SKIP_SRC, 0))
        else: rows.append((oo, ln, cur, len(z))); inline.append(z); cur += len(z)
    rows.sort(key=lambda r: (r[2], r[0]))
    assert sum(r[1] for r in rows) == rawlen
    return TAG2 + struct.pack('<III', rawlen, nseg, hb) + b''.join(struct.pack('<IIII', *r) for r in rows) + b''.join(inline)

def work_segments(job):         # pass 2: DCZ1/raw entry, or own inline streams + streams of the units it owns + skips
    i, rawpath, texdir, cache, refs, owned, grid = job # grid: see GRID; refs: sorted [(off, n)]; owned: {off}
    for k in STATS: STATS[k] = 0
    COV.clear()
    buf, skips, keys = rebuild_ex(open(rawpath, 'rb').read(), texdir)
    st, cv = dict(STATS), {k: list(v) for k, v in COV.items()}
    if not refs and not skips:
        d = chunked(buf, cache, grid)
        if isinstance(d, bytes): return i, len(buf), d, None, st, cv, keys
        return i, len(buf), None, d, st, cv, keys
    return i, len(buf), None, segments(buf, refs, owned, skips, cache, grid), st, cv, keys

def write_coverage(assets, cov):
    names = {k: v[0] for k, v in CONVERTERS.items()}
    if os.environ.get('DC_AFS_TEX', 'svr') == 'dt' and '.svr' not in names: names['.svr'] = 'pvrtex-dt (converted/tex)'
    with open(os.path.join(assets, 'converted/afs_coverage.csv'), 'w', newline='') as g:
        w = csv.writer(g); w.writerow(['leaf_ext', 'leaves', 'bytes_in', 'converted', 'converted_bytes_in', 'bytes_out', 'converter'])
        for k in sorted(cov, key=lambda k: -cov[k][1]): w.writerow([k] + cov[k] + [names.get(k, '')])
    conv_n = sum(v[2] for v in cov.values()); leaves = sum(v[0] for v in cov.values())
    print(f'leaf coverage: {conv_n}/{leaves} leaves converted, classes with a converter: {sorted(names) or "none"} (converted/afs_coverage.csv)')
    dead = sorted(k for k in CONVERTERS if cov.get(k, [0])[0] and not cov[k][2])
    if dead: raise RuntimeError('build_dc_afs: converters for %s converted none of their leaves (afs_coverage.csv)' % dead)

ORDER = 'afs_order.txt'          # in ASSETS_DIR: ids in the order their data lies in the AFS (tests/gdrom/afs_order.py)
def placement(assets, alias):
    """id -> place in the AFS: the ids ORDER lists first (an aliased id stands for the entry it names), the others by id"""
    ids = []
    for l in open(os.path.join(assets, ORDER)):
        for w in l.split('#')[0].split():
            lo, _, hi = w.partition('-'); ids += range(int(lo), int(hi or lo) + 1)
    rank = {}
    for i in ids: rank.setdefault(alias.get(i, i), len(rank))
    return lambda i: (rank.get(i, len(rank)), i)

GRID = 'afs_grid.txt'            # in ASSETS_DIR (afs_grid.py): 'offset: ids'. A 64 KiB RAM page of a file that is dropped
                                 # and read again in play starts at offset + k * 64 KiB of the file: with the streams
                                 # cut there a page is one stream (17.6 sectors read) and not two (31.7 sectors)
def page_grid(assets, alias):
    """id -> offset of the stream cuts; ids not listed: 0"""
    g = {}
    for l in open(os.path.join(assets, GRID)):
        off, _, ids = l.split('#')[0].partition(':')
        for i in map(int, ids.split()): g[alias.get(i, i)] = int(off) % CHUNK
    return g

def main_share(a, assets, out, jobs, cache, ex, texdir, entries, alias):
    min_share = int(a[a.index('--leaf-share') + 1])
    min_unit = int(a[a.index('--min-unit') + 1]) if '--min-unit' in a else 2048
    n = len(entries)
    at = placement(assets, alias); grid = page_grid(assets, alias)
    stored = [(int(r['afs_index']), os.path.join(ex, 'raw', r['raw_file'])) for r in entries if int(r['afs_index']) not in alias]
    stored.sort(key=lambda s: at(s[0]))
    first, dup_of, occ = {}, {}, {}
    with Pool(jobs) as pool:
        for i, digest, us in pool.imap(work_units, [(i, p, texdir, min_unit) for i, p in stored], chunksize=4):
            if digest in first: dup_of[i] = first[digest]; continue
            first[digest] = i
            for o, ln, h, z1 in us: occ.setdefault(h, []).append((i, o, ln, z1))
    groups = {}
    for h, oc in occ.items():
        if len(oc) < 2: continue
        groups.setdefault(tuple(sorted({e for e, _, _, _ in oc}, key=at)), []).append(h)
    plan = {}                         # entry -> {off: (n, sha1)}
    owner_of, n_groups, n_reads = {}, 0, {}
    for key, hs in groups.items():
        z = sum(occ[h][0][3] for h in hs)
        if not (z >= min_share or (len(key) == 1 and z >= 512)): continue
        n_groups += 1
        for h in hs:
            owner_of[h] = key[0]
            for e, o, ln, _ in occ[h]: plan.setdefault(e, {})[o] = (ln, h)
        for e in key[1:]: n_reads[e] = n_reads.get(e, 0) + 1
    pos = data_start(n); full = {}
    table = [None] * n; where = {}; tot = {'raw': 0, 'dcz2': 0, 'nseg_max': 0, 'hdr_max': 0, 'shared': 0, 'skip': 0}
    keys = {}
    cov = {}
    for k in STATS: STATS[k] = 0
    def jobs2():
        for i, p in stored:
            if i in dup_of: continue
            pl = plan.get(i, {})
            refs = sorted((o, ln) for o, (ln, h) in pl.items())
            seen, owned = set(), set()
            for o, ln in refs:
                h = pl[o][1]
                if owner_of[h] == i and h not in seen: owned.add(o); seen.add(h)
            yield i, p, texdir, cache, refs, owned, grid.get(i, 0)
    with open(out + '.tmp', 'wb') as f, Pool(jobs) as pool:
        f.write(b'\0' * pos)
        for i, rawlen, data, segs, st, cv, ks in pool.imap(work_segments, jobs2(), chunksize=4):
            keys |= ks
            for k in STATS: STATS[k] += st[k]
            for k, v in cv.items():
                c = cov.setdefault(k, [0, 0, 0, 0, 0])
                for j in range(5): c[j] += v[j]
            tot['raw'] += rawlen
            if segs is None:
                f.write(data); f.write(b'\0' * (-len(data) % 2048))
                table[i] = (pos, len(data)); full[table[i]] = rawlen; pos += len(data) + (-len(data) % 2048); continue
            pl = plan.get(i, {}); nseg = len(segs); hb = 16 + 16 * nseg
            inline, owned_streams, rows = [], [], []
            cur = pos + hb
            for oo, ln, z in segs:                      # own runs: inline, output order; skips: no stream
                if isinstance(z, str): rows.append((oo, ln, SKIP_SRC, 0)); tot['skip'] += ln
                elif isinstance(z, bytes):
                    rows.append((oo, ln, cur, len(z))); inline.append(z); cur += len(z)
            order = {}                                   # owned groups: grouped, first-appearance order
            for oo, ln, z in segs:                       # unit pieces: key (unit sha1, offset in the unit)
                if isinstance(z, tuple) and z[1] is not None:
                    h = pl[z[0]][1]
                    key = tuple(sorted({e for e, _, _, _ in occ[h]}, key=at))
                    order.setdefault(key, []).append(((h, oo - z[0]), z[1]))
            for key, lst in order.items():
                for hk, z in lst:
                    where[hk] = (cur, len(z)); owned_streams.append(z); cur += len(z)
            for oo, ln, z in segs:
                if isinstance(z, tuple):
                    src, zl = where[(pl[z[0]][1], oo - z[0])]
                    rows.append((oo, ln, src, zl))
            rows.sort(key=lambda r: (r[2], r[0]))
            assert sum(r[1] for r in rows) == rawlen
            head = TAG2 + struct.pack('<III', rawlen, nseg, hb) + b''.join(struct.pack('<IIII', *r) for r in rows)
            data = head + b''.join(inline) + b''.join(owned_streams)
            f.write(data); f.write(b'\0' * (-len(data) % 2048))
            table[i] = (pos, len(data)); full[table[i]] = rawlen; pos += len(data) + (-len(data) % 2048)
            assert all(r[1] <= CHUNK for r in rows if r[2] != SKIP_SRC)
            tot['dcz2'] += 1; tot['nseg_max'] = max(tot['nseg_max'], nseg); tot['hdr_max'] = max(tot['hdr_max'], hb)
            tot['shared'] += sum(len(z) for z in owned_streams)
        for i, b in dup_of.items(): table[i] = table[b]
        for i, b in alias.items(): table[i] = table[b]
        assert all(t is not None for t in table)
        write_table(f, table, full)
    os.replace(out + '.tmp', out)
    v = sorted(n_reads.get(i, 0) for i in first.values())
    print(f'{out}: {n} ids, {len(first)} stored, {len(alias)} language-aliased, {len(dup_of)} duplicate-aliased, '
          f'{pos/1e6:.1f} MB (uncompressed {tot["raw"]/1e6:.1f} MB, encoder clz1); leaf-share >= {min_share} B: '
          f'{n_groups} groups, {tot["shared"]/1e6:.1f} MB of shared streams, {tot["dcz2"]} DCZ2 entries, max {tot["nseg_max"]} '
          f'segments ({tot["hdr_max"]} header bytes); extra reads per entry median {v[len(v)//2]}, p90 {v[int(len(v)*.9)]}, '
          f'p99 {v[int(len(v)*.99)]}, max {v[-1]}; {tot["skip"]/1e6:.1f} MB in skip segments')
    return cov, keys

def data_start(n):
    """first byte behind the table (n entries + the directory entry) and the size list, each from a sector on"""
    return (8 + 8 * (n + 1) + 2047 & ~2047) + (8 + 4 * n + 2047 & ~2047)

def write_table(f, table, full):
    """AFS table, then from the next sector on the size list: 'USZ1', entry count, inflated bytes / 32 of every entry (0 = not a
    multiple of 32, or too large: the port then waits for the entry's own header). cri_adxf_dc.c load_partition keeps it resident:
    the game asks for a file's size in the update that opens it, and the disc need not answer."""
    n = len(table); u = [full[t] // 32 if not full[t] % 32 and full[t] < 1 << 25 else 0 for t in table]
    assert all(not o % 2048 and o >> 31 == 0 and s < 1 << 24 for o, s in table), 'AFS: a value does not fit the port\'s packed table'
    f.seek(0); f.write(b'AFS\0' + struct.pack('<I', n) + b''.join(struct.pack('<II', *t) for t in table) + struct.pack('<II', 0, 0))
    f.write(b'\0' * (-f.tell() % 2048) + b'USZ1' + struct.pack('<%dI' % (n + 1), n, *u))
    print(f'size list: {sum(x > 0 for x in u)} of {n} entries')

def load_plugins(a):
    """--plugin FILE.py ... in order: each module's CONVERTERS updates (and may chain) the ones loaded before it."""
    import importlib.util
    for i, x in enumerate(a):
        if x == '--plugin':
            spec = importlib.util.spec_from_file_location('afs_plugin_%d' % i, a[i + 1])
            m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
            CONVERTERS.update(m.CONVERTERS)
            SPLITS.update(getattr(m, 'SPLIT', {}))
            if getattr(m, 'PACK', None): PACKS.append(m.PACK)

def write_packs(out, keys):
    for fn in PACKS: fn(keys, os.path.dirname(os.path.abspath(out)))

def conv_tags(a):
    """what decides the stored leaves: every converter's cache tag (the plugins' tags cover their sources, plans and
    class tables), the stream encoder and the layout flags"""
    flags = ('leaf-share %s' % a[a.index('--leaf-share') + 1] if '--leaf-share' in a else '') + (' dedupe' if '--dedupe' in a else '')
    flags += ' order ' + hashlib.sha1(open(os.path.join(a[0], ORDER), 'rb').read()).hexdigest()[:12]
    flags += ' grid ' + hashlib.sha1(open(os.path.join(a[0], GRID), 'rb').read()).hexdigest()[:12]
    flags += ' USZ1'                                      # the size list (write_table)
    return ['%s\t%s' % kv for kv in sorted((k, v[0]) for k, v in CONVERTERS.items())] + \
           ['encoder\t' + ENC_TAG.decode(), 'flags\t' + flags]

def write_tags(a):
    """--tags STAMP: the stage stamp records conv_tags (check_tags compares it with the tree)"""
    if '--tags' in a:
        st = a[a.index('--tags') + 1]; os.makedirs(os.path.dirname(os.path.abspath(st)), exist_ok=True)
        open(st + '.tmp', 'w').write('\n'.join(conv_tags(a)) + '\n'); os.replace(st + '.tmp', st)

def check_tags(a):
    """--check-tags STAMP: exit 1 when the AFS stamp does not hold the tags the current tree builds with (a seeded or
    copied build dir whose ONEPS2.AFS came from other converters: 2026-12-21 a release GDI carried an AFS from before
    the UI class fix fd761aa1, options labels and VMU text at 1/8); --check-tags STAMP --rm also deletes the stamp so
    the next make rebuilds the AFS."""
    st = a[a.index('--check-tags') + 1]
    have = open(st).read().splitlines() if os.path.exists(st) else []
    want = conv_tags(a)
    if have == want: return 0
    diff = sorted(set(want) - set(have))
    print('build_dc_afs: %s does not match the tree (%s): %s' % (a[1], st if have else 'stamp without converter tags',
          '; '.join(diff[:4]) or 'order'), file=sys.stderr)
    if '--rm' in a and os.path.exists(st): os.unlink(st); print('build_dc_afs: removed %s (the AFS stage reruns)' % st, file=sys.stderr)
    return 1

def main(a):
    assets, out = a[0], a[1]
    if '--check-tags' in a:
        load_plugins(a); sys.exit(check_tags(a))
    jobs = int(a[a.index('--jobs') + 1]) if '--jobs' in a else 4
    if '--encoder' in a: sys.exit('build_dc_afs: --encoder was removed (zlib level 9 is the only encoder)')
    dedupe = '--dedupe' in a
    global LEAF_CACHE
    LEAF_CACHE = None if '--no-cache' in a else os.path.join(assets, 'converted/leaf_cache')
    load_plugins(a)
    ex = os.path.join(assets, 'extracted/oneps2')
    texdir = os.path.join(assets, 'converted/tex')
    cache = None if '--no-cache' in a else os.path.join(assets, 'converted/afs_cache')
    entries = list(csv.DictReader(open(os.path.join(ex, 'afs_entries.csv'))))
    n = len(entries)
    remap = list(csv.DictReader(open(os.path.join(assets, 'afs_langremap.csv'))))
    eng = {int(r['from_index']): int(r['to_index']) for r in remap if r['lang_code'] == '1'}   # base (JP) -> English
    alias = {}
    for r in remap:
        f, t = int(r['from_index']), int(r['to_index'])
        if r['lang_code'] == '1': alias[f] = t                # base id serves the English set
        else: alias[t] = eng.get(f, f)                        # other languages: English (base if none)
    assert not set(alias.values()) & set(alias), 'alias chains'
    if '--leaf-share' in a:
        cov, keys = main_share(a, assets, out, jobs, cache, ex, texdir, entries, alias)
        write_coverage(assets, cov)
        write_packs(out, keys)
        write_tags(a)
        return
    pos = data_start(n); full = {}
    table = [None] * n
    grid = page_grid(assets, alias)
    todo = [(int(r['afs_index']), os.path.join(ex, 'raw', r['raw_file']), texdir, cache, grid.get(int(r['afs_index']), 0))
            for r in entries if int(r['afs_index']) not in alias]
    todo.sort(key=lambda t, at=placement(assets, alias): at(t[0]))
    seen = {}; tot = {'raw': 0, 'dup': 0, 'dup_bytes': 0}; keys = {}
    for k in STATS: STATS[k] = 0
    with open(out + '.tmp', 'wb') as f, Pool(jobs) as pool:
        f.write(b'\0' * pos)
        cov = {}
        for i, rawlen, digest, data, st, cv, ks in pool.imap(work, todo, chunksize=4):   # ordered: output independent of jobs
            keys |= ks
            for k in STATS: STATS[k] += st[k]
            for k, v in cv.items():
                c = cov.setdefault(k, [0, 0, 0, 0, 0])
                for j in range(5): c[j] += v[j]
            tot['raw'] += rawlen
            if dedupe and digest in seen:
                table[i] = seen[digest]; tot['dup'] += 1; tot['dup_bytes'] += len(data) if isinstance(data, bytes) else 0; continue
            if not isinstance(data, bytes): data = dcz2_inline(pos, rawlen, data)   # entry with skip ranges
            f.write(data); f.write(b'\0' * (-len(data) % 2048))
            table[i] = (pos, len(data)); seen[digest] = table[i]; full[table[i]] = rawlen
            pos += len(data) + (-len(data) % 2048)
        for i, b in alias.items(): table[i] = table[b]
        assert all(t is not None for t in table)
        write_table(f, table, full)
    os.replace(out + '.tmp', out)
    write_coverage(assets, cov)
    write_packs(out, keys)
    write_tags(a)
    print(f'{out}: {n} ids, {len(todo) - tot["dup"]} stored, {len(alias)} language-aliased, {tot["dup"]} duplicate-aliased '
          f'({tot["dup_bytes"]/1e6:.1f} MB saved), {pos/1e6:.1f} MB (uncompressed {tot["raw"]/1e6:.1f} MB, encoder clz1); '
          f'svr {STATS["svr"]} {STATS["svr_in"]/1e6:.1f} MB -> {STATS["svr_out"]/1e6:.1f} MB, missing dt {STATS["missing_dt"]}')

if __name__ == '__main__':
    main(sys.argv[1:])
