#!/usr/bin/env python3
"""Data-only entry points + exit path test (docs/ABI_AUDIT.md section 19).
usage, from ports/dreamcast after `. ./env.sh`:  ~/src/venv/bin/python tests/audit/pmf/run.py
  1 tools/audit/patches/pmf_entries.patch applies to (or is integrated in) tools/gamelink.py; data_entries() from a
    patched copy: synthetic image (PMF member thunk after `j`, virtual-call thunk, frame-opening task entry after
    `jr t9` in; jump-table label after `jr t0`, bad-delta PMF, mid-function word, known start out); real binary.
  2 the b18 class: the code at 0x351C90 is `j 0x3444B0` after the previous thunk's `j`, held only by the PMF
    {0, -1, 0x351C90} at 0x760370; CConverse_SqDispatch 0x356A00 calls __ptmf_scall 0x53A030 (lw t9 0/4/8, jr t9).
  3 census (tools/audit/pmf_census.py) of the b18 link (build-abi/pmf/fnptr_b18.c, funcaddrs_b18.txt): 181 entry
    points outside discovery (111 PMF, 70 table), 111 reachable by the closure window and not linked, 0x351C90 among
    them; with the patched link (build-abi/pmf/fix/fnptr.c, when present): 0.
  4 exit path: SNDFI.IRX's R_MIPS_32 word at image +0x12EB8 holds 0x12F44 ("SNDF Driver Ver ..."), rebased in place by
    sndfi_relocate; a second rebase at the b18 image base 0x8c290b40 gives the faulting va 0x185345c4.
    tools/audit/patches/exit_halt.patch applies to (or is integrated in) src/main.c; the patched main.c compiles
    (kos-cc), registers dc_exit_halt with atexit and keeps dc_first_entry in .data.
Output: build-abi/pmf/test/. Exit status 0 = all checks pass."""
import os, sys, re, subprocess, tempfile, shutil, struct, types
PORT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
REPO = os.path.dirname(os.path.dirname(PORT))
os.chdir(PORT)
sys.path.insert(0, os.path.join(PORT, 'tools')); sys.path.insert(0, os.path.join(PORT, 'tests', 'audit'))
import patchstate as PS
O = os.path.join('build-abi', 'pmf', 'test'); os.makedirs(O, exist_ok=True)
FAILS = []
def check(name, ok, detail=''):
    print(('ok   ' if ok else 'FAIL ') + name + (f'  ({str(detail)[:300]})' if detail and not ok else ''))
    if not ok: FAILS.append(name)

def patched(patch, rel):
    """-> path of rel with the patch: the tree file when integrated, else a patched copy in a temp tree"""
    pp = os.path.join('tools', 'audit', 'patches', patch)
    if PS.integrated(pp)[0]: return os.path.join(PORT, rel), True
    td = tempfile.mkdtemp(prefix='pmf'); dst = os.path.join(td, 'ports', 'dreamcast', rel)
    os.makedirs(os.path.dirname(dst)); shutil.copy(os.path.join(PORT, rel), dst)
    r = subprocess.run(['patch', '-p1', '-s', '-d', td, '-i', os.path.abspath(pp)], capture_output=True, text=True)
    check(f'{patch} applies to the current {rel}', r.returncode == 0, r.stdout + r.stderr)
    return dst, False

# 1 patch + data_entries
gl_path, inte = patched('pmf_entries.patch', 'tools/gamelink.py')
G = types.ModuleType('gamelink_pmf'); G.__file__ = os.path.join(PORT, 'tools', 'gamelink.py'); sys.modules['gamelink_pmf'] = G
exec(compile(open(gl_path).read(), G.__file__, 'exec'), G.__dict__)
check('pmf_entries.patch integrated or applied (data_entries defined, called in discovery)',
      hasattr(G, 'data_entries') and 'inv |= data_entries(img, w32, inv)' in open(gl_path).read())
j = lambda t: (2 << 26) | ((t >> 2) & 0x3FFFFFF)
I = lambda op, rs, rt, imm: (op << 26) | (rs << 21) | (rt << 16) | (imm & 0xFFFF)
R = lambda rs, rt, rd, fn: (rs << 21) | (rt << 16) | (rd << 11) | fn
T = 0x00351C60; code = {}
def put(a, *ws):
    for k, w in enumerate(ws): code[a + 4 * k] = w
put(T, j(0x3440B0), 0, 0, 0); put(T + 0x10, j(0x3444B0), 0, 0, 0)
put(T + 0x20, I(0x23, 4, 25, 0x1C), I(0x23, 25, 25, 0x110), R(25, 0, 0, 8), 0)
put(T + 0x30, I(0x09, 29, 29, 0xFFE0), R(0, 0, 0, 0x25), R(31, 0, 0, 8), I(0x09, 29, 29, 0x20))
put(T + 0x40, I(0x23, 4, 8, 0), R(8, 0, 0, 8), 0, I(0x09, 0, 2, 1))
put(T + 0x50, I(0x09, 0, 2, 2), R(31, 0, 0, 8), 0, 0)
img = struct.pack('<22I', 0, 0, 0xFFFFFFFF, T + 0x10, 0, (-8) & 0xFFFFFFFF, 0xFFFFFFFF, T + 0x20, 0, 0, 0x10020002, T + 0x30, 0,
                  T + 0x4C, T + 0x4C, 5, 0xFFFFFFFF, T + 0x4C, 0, 0xFFFFFFFF, T + 0x54, T)
got = G.data_entries(img, lambda a: code.get(a, 0), {T})
check('synthetic: PMF member thunk, virtual-call thunk, frame-opening task entry in; jump-table label, bad-delta PMF, '
      'mid-function word, known start out', got == {T + 0x10, T + 0x20, T + 0x30}, sorted(map(hex, got)))
elf = open(os.path.join(REPO, 'orig', 'SLUS_218.46'), 'rb').read(); data = G.psdata_img()
w32 = lambda a: struct.unpack_from('<I', elf, 0x200 + a - 0xD0000)[0]
d32 = lambda a: struct.unpack_from('<I', data, a - 0x00600000)[0]
allents = G.data_entries(data, w32, set())
check('real binary: 0x351C90 / 0x16B4A0 / 0x32DA20 in, jump-table labels 0x64D748 / 0x5C3828 out',
      {0x351C90, 0x16B4A0, 0x32DA20} <= allents and not {0x64D748, 0x5C3828} & allents)

# 2 the b18 call
check('0x351C90 = j 0x3444B0; nop; nop; nop, after the 0x351C80 thunk\'s j',
      [w32(0x351C90 + 4 * k) for k in range(4)] == [j(0x3444B0), 0, 0, 0] and w32(0x351C80) >> 26 == 2)
pmf_words = [o for o in range(0x600000, 0x8CEA00, 4) if d32(o) == 0x351C90]
check('0x351C90 is held only by the PMF {0, -1, 0x351C90} at 0x760370', pmf_words == [0x760378]
      and d32(0x760370) == 0 and d32(0x760374) == 0xFFFFFFFF, [hex(o) for o in pmf_words])
check('CConverse_SqDispatch 0x356A00 calls __ptmf_scall 0x53A030 (lw t9 0/4/8 off the PMF, jr t9)',
      w32(0x356A7C) == (3 << 26) | (0x53A030 >> 2) and w32(0x53A030) == 0x8F210000 and w32(0x53A038) == 0x8F390008
      and w32(0x53A05C) == 0x03200008)

# 3 census
def census(fnptr, base):
    r = subprocess.run([sys.executable, os.path.join('tools', 'audit', 'pmf_census.py'), '--gamelink', gl_path, fnptr, base],
                       capture_output=True, text=True)
    open(os.path.join(O, os.path.basename(os.path.dirname(fnptr)) + '_' + os.path.basename(fnptr) + '.txt'), 'w').write(r.stdout + r.stderr)
    return r
B18 = os.path.join('build-abi', 'pmf')
if os.path.exists(os.path.join(B18, 'fnptr_b18.c')):
    r = census(os.path.join(B18, 'fnptr_b18.c'), os.path.join(B18, 'funcaddrs_b18.txt'))
    check('census b18: 181 entry points outside discovery (111 PMF, 70 table), 111 reachable and not linked, 0x351C90 among them',
          'pmf   targets 111 ' in r.stdout and 'table targets 70 ' in r.stdout and '181 data-only entry points' in r.stdout
          and '111 reachable and not linked' in r.stdout and 'REACHABLE-UNLINKED pmf func_00351C90' in r.stdout, r.stdout[-400:])
else: print('info census: build-abi/pmf/fnptr_b18.c snapshot missing, b18 census skipped')
FIX = os.path.join(B18, 'fix', 'fnptr.c')
if os.path.exists(FIX):
    r = census(FIX, os.path.join(B18, 'funcaddrs_b18.txt'))
    check('census of the patched link: 0 reachable and not linked', ' 0 reachable and not linked' in r.stdout, r.stdout[-600:])
else: print('info census: no patched-link snapshot (build-abi/pmf/fix/fnptr.c), skipped')

# 4 exit path
gen = os.path.join('build', 'aica', 'sndfi_gen.c')
if os.path.exists(gen):
    s = open(gen).read(); i = s.index('u8 sndfi_img['); a = s.index('{', i); b = s.index('};', a)
    im = bytes(int(x) for x in re.findall(r'\d+', s[a + 1:b]))
    lo = re.search(r'sndfi_lo = (0x[0-9a-fA-F]+)', s)   # irx2c stores the image from sndfi_lo (leading code not stored)
    if lo: im = bytes(int(lo.group(1), 16)) + im
    offs = [int(x, 16) for x in re.findall(r'0x[0-9a-fA-F]+', re.search(r'sndfi_r32\[\] = \{(.*?)\};', s, re.S).group(1))]
    hit = [o for o in offs if struct.unpack_from('<I', im, o)[0] == 0x12F44]
    check('SNDFI.IRX: R_MIPS_32 word +0x12EB8 holds 0x12F44 ("SNDF Driver Ver"), rebased in place by sndfi_relocate; '
          'twice at base 0x8c290b40 -> 0x185345c4 (b18 reboot TEA)',
          hit == [0x12EB8] and im[0x12F44:0x12F44 + 15] == b'SNDF Driver Ver' and 'MW(B + sndfi_r32[i]) += B' in s
          and (2 * 0x8C290B40 + 0x12F44) & 0xFFFFFFFF == 0x185345C4, [hex(o) for o in hit])
else: print('info exit: build/aica/sndfi_gen.c missing, SNDFI relocation check skipped')
mc, inte_m = patched('exit_halt.patch', 'src/main.c')
t = open(mc).read()
check('exit_halt.patch integrated or applied (atexit(dc_exit_halt), .data first-entry guard)',
      'atexit(dc_exit_halt);' in t and 'static volatile int dc_first_entry = 1;' in t and 'if (!dc_first_entry) dc_halt(' in t)
if shutil.which('kos-cc') and os.environ.get('KOS_CFLAGS'):
    o = os.path.join(O, 'main.o')
    r = subprocess.run(['kos-cc'] + os.environ['KOS_CFLAGS'].split() + ['-I' + os.path.join(PORT, 'src'), '-Wall', '-c', mc, '-o', o],
                       capture_output=True, text=True)
    sy = subprocess.run(['sh-elf-objdump', '-t', '-r', o], capture_output=True, text=True).stdout if not r.returncode else ''
    check('patched main.c compiles; dc_first_entry in .data; main references atexit and dc_exit_halt',
          not r.returncode and re.search(r'\.data\S*\s+00000004 _dc_first_entry', sy) and '_atexit' in sy and '_dc_exit_halt' in sy,
          r.stderr[-300:])
else: print('info exit: kos-cc / KOS_CFLAGS missing (. ./env.sh), main.c compile skipped')

print(f'pmf test: {len(FAILS)} failures')
sys.exit(1 if FAILS else 0)
