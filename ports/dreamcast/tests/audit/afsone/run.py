#!/usr/bin/env python3
"""Zero-length one. container entries (docs/ABI_AUDIT.md section 23; tools/audit/patches/afs_zero_entry.patch).

HEAP_ALLOC BAD TEMP 0x8585916C (stg131 0x3C, Dragon Road 2nd load cycle; b21 stack: new 0xD6BE0 <- func_000FD750+0x134
<- func_000FD750 (recursion) <- func_000FD610 <- MActionSonic load func_000E9260). The original one. walker 0xFD750
recurses into EVERY entry whose name holds ".one" / ".ONE" and reads its count at child+4, whatever the entry size;
then new(count * 44 + 16). The original packer gives a size-0 entry its own zero-filled 32-byte slot (count 0);
build_dc_afs.rebuild() gave it none, so it pointed at the next entry ("space   " -> 0x20202065).
  1 patch applies / integrated
  2 original evidence: FD610 -> FD750 (a2 = buffer, t0 = "DATA"); FD750 reads the count bytewise at a2+4, new(n*44+16),
    recursion with a2 = base + entry offset; 0x20202065 * 44 + 16 = 0x8585916C (mod 2^32); "space   " LE = 0x20202065
  3 synthetic container: patched rebuild -> size-0 child reads count 0; unpatched -> 0x20202065
  4 every raw ONEPS2.AFS one. container (4783): original 0 bad walks; patched rebuild 0; unpatched 75 + 88 size-0
    .one children whose header reads a nonzero count (0x20202065 garbage, or 1..0x260 phantom children: the next
    container's entries walked again)
  5 built DC ONEPS2.AFS newer than the integrated patch: 0 bad walks (else info: current count)
Exit status 0 = all checks pass."""
import os, sys, re, struct, subprocess, tempfile, shutil, zlib, importlib.util
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..', 'assets', 'tools'))
from dczcodec import stream_decode
PORT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))); os.chdir(PORT)
REPO = os.path.dirname(os.path.dirname(PORT))
sys.path.insert(0, os.path.join(PORT, 'tests', 'audit')); sys.path.insert(0, os.path.join(PORT, 'assets', 'tools'))
import patchstate as PS
FAILS = []
def check(name, ok, detail=''):
    print(('ok   ' if ok else 'FAIL ') + name + (f'  ({str(detail)[:300]})' if detail and not ok else ''))
    if not ok: FAILS.append(name)
B = open(os.path.join(REPO, 'orig', 'SLUS_218.46'), 'rb').read()
w = lambda a: struct.unpack_from('<I', B, 0x200 + a - 0xD0000)[0]
JAL = lambda t: 0x0C000000 | (t >> 2)
PATCH = os.path.join('tools', 'audit', 'patches', 'afs_zero_entry.patch')
RAW_AFS = os.path.expanduser('~/Desktop/game/PS2ROOT/ONEPS2.AFS')
DC_AFS = os.path.join('assets', 'converted', 'disc', 'ONEPS2.AFS')

# 1
integ = PS.integrated(PATCH)[0]
td = tempfile.mkdtemp(prefix='afsone')
NEW = os.path.join(td, 'ports', 'dreamcast', 'assets', 'tools', 'build_dc_afs.py'); os.makedirs(os.path.dirname(NEW))
shutil.copy(os.path.join('assets', 'tools', 'build_dc_afs.py'), NEW)
if integ: check('afs_zero_entry.patch integrated', True)
else:
    r = subprocess.run(['patch', '-p1', '-s', '-d', td, '-i', os.path.abspath(PATCH)], capture_output=True, text=True)
    check('afs_zero_entry.patch applies to the current assets/tools/build_dc_afs.py', r.returncode == 0, r.stdout + r.stderr)
def load(p, name):
    s = importlib.util.spec_from_file_location(name, p); m = importlib.util.module_from_spec(s); s.loader.exec_module(m); return m
new = load(NEW, 'bdafs_new')
old = None
if not integ: old = load(os.path.join('assets', 'tools', 'build_dc_afs.py'), 'bdafs_old')

# 2
LBU_A0_4_V0 = 0x90440004   # lbu a0, 4(v0)
check('FD610 calls FD750 (a2 = lw 4(s0) buffer, a3 = 0, t0 = "DATA" 0x7A8E30)',
      w(0xFD6D8) == JAL(0xFD750) and w(0xFD6CC) == 0x8E060004 and w(0xFD6D4) == 0x0000382D and w(0xFD6DC) == 0x25088E30)
check('FD750: count read bytewise at a2+4 (lbu a0, 4(v0)), new(count * 44 + 16) at 0xFD848',
      w(0xFD770) == 0x00C0A02D and w(0xFD818) == LBU_A0_4_V0 and w(0xFD848) == JAL(0xD6BE0) and w(0xFD84C) == 0x24440010)
check('FD750 recursion at 0xFD95C with a2 = buffer + entry offset (s6)', w(0xFD95C) == JAL(0xFD750) and w(0xFD93C) == 0x02C0302D)
n = struct.unpack('<I', b'e   ')[0]
check('bytes "e   " (from "space   ") = 0x20202065; 0x20202065 * 44 + 16 = 0x8585916C mod 2^32',
      n == 0x20202065 and (n * 44 + 16) & 0xFFFFFFFF == 0x8585916C)
check('E9260 (MActionSonic load, state at +0x24) starts loads with FD460 and polls FD610', w(0xE930C) == JAL(0xFD460) and w(0xE9330) == JAL(0xFD610))

# 3
def ent(name, sub): return (name.encode().ljust(56, b'\0'), sub)
def container(items):
    hdr = 8 + 64 * len(items); pos = (hdr + 31) & ~31; table = b'one.' + struct.pack('<I', len(items)); blob = b''
    for raw, sub in items:
        table += raw + struct.pack('<II', pos + len(blob), len(sub)); blob += sub + b'\0' * (-len(sub) % 32 if sub else 32)
    return table + b'\0' * (pos - hdr) + blob
syn = container([ent('stage_effect.one', b''), ent('space.bin', b'space   ')])
def child_count(buf):
    off = struct.unpack_from('<I', buf, 8 + 56)[0]
    return struct.unpack_from('<I', buf + b'\0' * 8, off + 4)[0]
cn = child_count(new.rebuild(syn, None)); co = child_count(old.rebuild(syn, None)) if old else None
check(f'synthetic: patched rebuild size-0 .one child count {cn:#x} (0)' + (f'; unpatched {co:#x}' if old else ''),
      cn == 0 and (old is None or co == 0x20202065))

# 4
def walk(b, base, out, depth=0):
    if base + 8 > len(b): out.append(('OOB', base)); return
    k = struct.unpack_from('<I', b, base + 4)[0]
    if k > 4096: out.append((hex(k), b[base:base + 8])); return
    for j in range(k):
        e = base + 8 + j * 64
        if e + 64 > len(b): out.append(('entryOOB', j)); return
        nm = b[e:e + 56].split(b'\0')[0]; off = struct.unpack_from('<I', b, e + 56)[0]
        sz = struct.unpack_from('<I', b, e + 60)[0]
        if (b'.ONE' in nm or b'.one' in nm) and not sz and struct.unpack_from('<I', b + b'\0' * 8, base + off + 4)[0]:
            out.append(('size-0 child count', struct.unpack_from('<I', b + b'\0' * 8, base + off + 4)[0]))   # phantom children
        if (b'.ONE' in nm or b'.one' in nm) and depth < 8: walk(b, base + off, out, depth + 1)
def decode(f, off, size):
    f.seek(off); d = f.read(size)
    lz = d[:4] in (b'DCZ3', b'DCZ4')
    if d[:4] in (b'DCZ1', b'DCZ3'): return stream_decode(lz, d[16:16 + struct.unpack_from('<I', d, 8)[0]], struct.unpack_from('<I', d, 4)[0])
    if d[:4] in (b'DCZ2', b'DCZ4'):
        raw, ns, hb = struct.unpack_from('<III', d, 4); o = bytearray(raw)
        for k in range(ns):
            oo, rl, src, zl = struct.unpack_from('<IIII', d, 16 + 16 * k); f.seek(src); o[oo:oo + rl] = stream_decode(lz, f.read(zl), rl) if zl else bytes(rl)
        return bytes(o)
    return d
def table(p):
    f = open(p, 'rb'); f.seek(4); c = struct.unpack('<I', f.read(4))[0]; return f, [struct.unpack('<II', f.read(8)) for _ in range(c)]
if os.path.exists(RAW_AFS):
    f, tab = table(RAW_AFS); tot = {'raw': 0, 'new': 0, 'old': 0}; nc = 0
    for o, s in tab:
        if not s: continue
        f.seek(o); d = f.read(s)
        if d[:4] != b'one.': continue
        nc += 1
        for nm, b in (('raw', d), ('new', new.rebuild(d, None))) + ((('old', old.rebuild(d, None)),) if old else ()):
            out = []; walk(b, 0, out); tot[nm] += len(out)
    check(f'{nc} raw one. containers: bad walks original {tot["raw"]}, patched rebuild {tot["new"]}'
          + (f', unpatched {tot["old"]}' if old else ''), nc > 4000 and tot['raw'] == 0 and tot['new'] == 0)
else: print('info: no raw ONEPS2.AFS at ' + RAW_AFS + ': section 4 skipped')
# 6 whole-AFS structural diff (tools/audit/afs_layout.py): after the AFS rebuild only the intended .fco / .fte
# substitutions (buttons / vmutext, round-trip serializer) remain
if integ and os.path.exists(DC_AFS) and os.path.getmtime(DC_AFS) > os.path.getmtime(os.path.join('assets', 'tools', 'build_dc_afs.py')):
    r = subprocess.run([sys.executable, os.path.join('tools', 'audit', 'afs_layout.py'), DC_AFS, RAW_AFS], capture_output=True, text=True)
    m = re.search(r'afs_layout findings: (.*) ->', r.stdout); kinds = {x.rsplit(' ', 1)[0] for x in m.group(1).split(', ')} if m and m.group(1) != 'none' else set()
    check(f'afs_layout: findings {sorted(kinds)} only .fco / .fte substitutions', m is not None and kinds <= {'.fco leaf changed', '.fte leaf changed'}, r.stdout[-300:] + r.stderr[-200:])
else: print('info: section 6 (afs_layout on the built AFS) runs after integration + AFS rebuild')

# 5
if os.path.exists(DC_AFS):
    f, tab = table(DC_AFS); bad = 0
    for o, s in tab:
        if not s: continue
        try: d = decode(f, o, s)
        except Exception: continue
        if d[:4] != b'one.': continue
        out = []; walk(d, 0, out); bad += len(out)
    if integ and os.path.getmtime(DC_AFS) > os.path.getmtime(os.path.join('assets', 'tools', 'build_dc_afs.py')):
        check(f'built DC ONEPS2.AFS: {bad} bad walks', bad == 0)
    else: print(f'info: built DC ONEPS2.AFS (pre-fix build): {bad} bad walks')
shutil.rmtree(td, ignore_errors=True)
print(f'afsone test: {len(FAILS)} failures')
sys.exit(1 if FAILS else 0)
