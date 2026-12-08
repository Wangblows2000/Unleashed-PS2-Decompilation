#!/usr/bin/env python3
"""Float-semantics audit test (docs/ABI_AUDIT.md section 17).
usage, from ports/dreamcast after `. ./env.sh`:  ~/src/venv/bin/python tests/audit/fpsem/run.py
  1 probe (tools/audit/fpsem/fpsem_probe.h) on a fake SH-4 context, host g++ (probe_test.cpp): event classes, the EE /
    SH7750 reference model (x/0, inf*0, NaN-pattern add, fused vs two-step madd, NaN compares, ftrc of NaN, sqrt of a
    negative, denormal operands under DN=1), load addresses, the store watch.
  2 static scan (tools/audit/fpsem_scan.py reach()): a casesi table, a literal pool and dead padding that decode as
    F-line opcodes are not counted; the bounded table is followed.
  3 report (tools/audit/fpsem_report.py): probe rows join function ranges, per-kind sums, the executed-class split.
  4 fpsem_flags.patch applies (or is integrated): FLAGS += -ffp-contract=off, mips2c units only += -fno-math-errno.
    With gamelink's FLAGS the madd / vmadd / mul+add / dot fixture (fx_madd.cpp) compiles to FMAC, with the patch to
    FMUL + FADD only. The mips2c PRELUDE fixture (sqrt.s, vsqrt, dc_ee_rsqrtf) calls sqrtf without the patch, inlines
    FSQRT with it (no FSRRA).
  6 sqrt_eq.cpp: the linked newlib __ieee754_sqrtf machine code (from the game ELF) on an SH-4 interpreter equals FSQRT
    bit for bit under RM=01 / DN=1 on the inputs translated code passes (|x|), except denormals (FSQRT 0 = EE).
  5 per snapshot build-abi/fpsem/gdi_*: every translated fdiv sits in a function with the EE saturation literal; every
    generated VU sqrt is sqrtf(fabsf()); per boot table build-abi/fpsem/*3600.tsv: RM=01 / DN=1 only, no x/0, inf or
    negative sqrt, and (reference-model tables) no deviation in the fixed classes or in a compare.
Output: build-abi/fpsem/test/. Exit status 0 = all checks pass."""
import os, sys, subprocess, tempfile, shutil, glob
PORT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
os.chdir(PORT)
sys.path.insert(0, os.path.join(PORT, 'tools', 'audit'))
import fpsem_scan as S
import fpsem_report as R
O = os.path.join('build-abi', 'fpsem', 'test'); os.makedirs(O, exist_ok=True)
FAILS = []
def check(name, ok, detail=''):
    print(('ok   ' if ok else 'FAIL ') + name + (f'  ({str(detail)[:300]})' if detail and not ok else ''))
    if not ok: FAILS.append(name)

# 1 probe
exe = os.path.join(O, 'probe_test')
r = subprocess.run(['tools/memguard.sh', '600', 'g++', '-O1', '-frounding-math', '-Wall', '-Itools/audit/fpsem', '-o', exe,
                    'tests/audit/fpsem/probe_test.cpp'], capture_output=True, text=True)
check('probe_test.cpp builds (g++ -frounding-math -Wall, no warnings)', r.returncode == 0 and 'warning' not in r.stderr, r.stderr[-400:])
if r.returncode == 0:
    r = subprocess.run([exe], capture_output=True, text=True)
    for l in r.stdout.splitlines():
        if l.startswith(('ok', 'FAIL')): print('     ' + l)
    check('probe: EE / SH7750 reference and event classes (probe_test: 0 failures)', r.returncode == 0 and 'probe_test: 0 failures' in r.stdout,
          r.stdout[-300:])

# 2 scan: recursive descent
a = 0x8C000000
hw = [0xE102,            # 0  mov #2,r1
      0x3416,            # 1  cmp/hi r1,r4
      0x8908,            # 2  bt 12 (default)
      0xC702,            # 3  mova table (index 8),r0
      0x344C,            # 4  add r4,r4
      0x044D,            # 5  mov.w @(r0,r4),r4
      0x0423,            # 6  braf r4
      0x0009,            # 7  nop
      6, 6, 12,          # 8-10 table: cases -> 11, 11, 14 (relative to braf + 4 = index 8)
      0xF210,            # 11 fadd fr1,fr2
      0x000B, 0x0009,    # 12 rts; 13 nop
      0xD101,            # 14 mov.l @(lit 18),r1
      0xAFFA,            # 15 bra 11
      0xF213,            # 16 fdiv fr1,fr2 (delay slot)
      0xF3F3,            # 17 padding (reads as fdiv)
      0xFFFF, 0xF00E]    # 18-19 literal (reads as fmac)
code = S.reach(hw, a)
check('scan reach(): casesi table followed (bound from cmp/hi), table / literal / padding not decoded',
      code == {0, 1, 2, 3, 4, 5, 6, 7, 11, 12, 13, 14, 15, 16}, sorted(code))
check('scan case_count(): mov #2 + cmp/hi -> 3 entries', S.case_count(hw, 3) == 3, S.case_count(hw, 3))
fl = [h for i, h in enumerate(hw) if i in code and h >> 12 == 0xF]
check('scan: F-line opcodes on reached code = fadd + fdiv (a linear sweep also counts 0xF3F3, 0xFFFF, 0xF00E)',
      fl == [0xF210, 0xF213], [hex(x) for x in fl])

# 3 report join
td = tempfile.mkdtemp(prefix='fpsem')
try:
    open(os.path.join(td, 'sh4_fp_ranges.tsv'), 'w').write('8c010000\t64\tfunc_A\ttranslated\n8c020000\t32\tfunc_B\tdecomp\n')
    pr = os.path.join(td, 'p.tsv')
    open(pr, 'w').write('# fpsem: fp_ops 100 arith 40\n# total opnd_nan 5\n'
                        '8c010004\topnd_nan\t3\t7ff38a00\t00000000\t8c020010\n'
                        '8c010008\topnd_nan\t2\tffb38a00\t00000000\t8c020010\n'
                        '8c020004\texec\t7\t0000f213\t00000000\t00000000\n'
                        '8c020006\texec\t5\t0000f1fd\t00000000\t00000000\n'
                        '8c030000\tload_nan\t1\tffffffff\t8c123450\t00000000\n')
    hdr, ev, out = R.summarize(td, pr)
    rows = [l.rstrip('\n').split('\t') for l in open(out)][1:]
    check('report: header, per-kind sums, distinct pcs, caller resolved to a function, unknown pc kept',
          hdr == {'fp_ops': 100, 'arith': 40, 'opnd_nan': 5} and ev['opnd_nan']['translated'][0] == 5 and ev['opnd_nan']['translated'][1] == 2
          and ['opnd_nan', 'translated', 'func_A', '2', '5', '7ff38a00', '00000000', 'func_B'] in rows and ev['load_nan']['?'][0] == 1,
          (hdr, rows))
    ex = R.executed(td, pr)
    check('report: executed classes from the exec opcodes (fdiv 0xF213, ftrv 0xF1FD)',
          dict(ex['decomp']) == {'fdiv': [1, 7], 'ftrv': [1, 5]}, dict(ex['decomp']))
finally:
    shutil.rmtree(td)

# 4 tools/audit/patches/fpsem_flags.patch (gamelink FLAGS += -ffp-contract=off; mips2c units += -fno-math-errno)
sys.path.insert(0, os.path.join(PORT, 'tools')); sys.path.insert(0, os.path.join(PORT, 'tests', 'audit'))
import gamelink as G
import patchstate as PS
import mips2c
pp = os.path.join('tools', 'audit', 'patches', 'fpsem_flags.patch')
r = subprocess.run(['patch', '-p1', '-s', '--dry-run', '-d', os.path.dirname(os.path.dirname(PORT)), '-i', os.path.abspath(pp)],
                   capture_output=True, text=True)
inte = PS.integrated(pp)[0]
check('fpsem_flags.patch applies to (or is integrated in) tools/gamelink.py', inte or r.returncode == 0, r.stdout + r.stderr)
pl = open(pp).read().splitlines()
added = [l for l in pl if l.startswith('+FLAGS')]
check('fpsem_flags.patch adds exactly -ffp-contract=off to FLAGS',
      len(added) == 1 and "'-ffp-contract=off'" in added[0] and added[0].replace("'-ffp-contract=off', ", '')[1:].strip() ==
      [l for l in pl if l.startswith('-FLAGS')][0][1:].strip(), added)
m2c = [l for l in pl if l.startswith('+M2C_FLAGS')]; ab = [l for l in pl if l.startswith('+') and 'abi = ' in l]
check("fpsem_flags.patch: M2C_FLAGS = ['-fno-math-errno'], used for /mips2c/ units only (decomp keeps __wrap_sqrtf)",
      m2c == ["+M2C_FLAGS = ['-fno-math-errno']"] and len(ab) == 1 and "abi = M2C_FLAGS if '/mips2c/' in src else" in ab[0]
      and 'M2C_FLAGS' not in ab[0].split(' else ', 1)[1], (m2c, ab))
base = [f for f in G.FLAGS if f != '-ffp-contract=off']
def objdump(src, flags, tag):
    o = os.path.join(O, f'{tag}.o')
    r = subprocess.run(['tools/memguard.sh', '600', G.CXX] + flags + [src, '-o', o], capture_output=True, text=True)
    return subprocess.run(['sh-elf-objdump', '-dr', o], capture_output=True, text=True).stdout if r.returncode == 0 else None
def fmac_count(flags, tag):
    d = objdump('tests/audit/fpsem/fx_madd.cpp', flags, f'fx_madd_{tag}')
    return (None, None) if d is None else (d.count('\tfmac\t'), d.count('\tfmul\t'))
on, off = fmac_count(base, 'contract'), fmac_count(base + ['-ffp-contract=off'], 'off')
check('gamelink FLAGS contract madd / vmadd / mul+add / dot+w into FMAC (the class exists)', on[0] is not None and on[0] >= 4, on)
check('with -ffp-contract=off: no FMAC, each one became a separate FMUL (+ FADD): two roundings, as the EE',
      off[0] == 0 and on[0] is not None and off[1] == on[0] + on[1], (on, off))
fx = os.path.join(O, 'fx_sqrt.cpp')
open(fx, 'w').write(mips2c.PRELUDE + '\nextern "C" f32 fx_sqrt(f32 a) { f32 f0; f0 = sqrtf(fabsf(a)); return f0; }\n'
                    'extern "C" f32 fx_rsqrt(f32 a, f32 b) { return dc_ee_rsqrtf(a, b); }\n'
                    'extern "C" f32 fx_vsqrt(void) { dc_vu0_q = sqrtf(fabsf(dc_vu0_vf[3][1])); return dc_vu0_q; }\n')
d0, d1 = objdump(fx, base, 'fx_sqrt_call'), objdump(fx, base + ['-ffp-contract=off', '-fno-math-errno'], 'fx_sqrt_inline')
n0 = (d0 or '').count('R_SH_DIR32\t_sqrtf'); n1 = (d1 or '').count('R_SH_DIR32\t_sqrtf'); fs = (d1 or '').count('\tfsqrt\t')
check('mips2c PRELUDE fixture (sqrt.s, dc_ee_rsqrtf, vsqrt): FLAGS call sqrtf 3x; with -fno-math-errno 0 calls, 3 inline FSQRT, no FSRRA',
      d0 is not None and d1 is not None and n0 == 3 and n1 == 0 and fs == 3 and 'fsrra' not in d1, (n0, n1, fs))

# 5 snapshots (build-abi/fpsem/gdi_*) and boot tables (build-abi/fpsem/*3600.tsv)
for snap in sorted(glob.glob(os.path.join('build-abi', 'fpsem', 'gdi_*'))):
    st = os.path.join(snap, 'sh4_sites.tsv')
    if not os.path.exists(st): continue
    rows = [l.rstrip('\n').split('\t') for l in open(st)]; h = rows[0]; rows = rows[1:]
    ix = {k: h.index(k) for k in ('kind', 'fdiv', 'fmax_lit')}
    bad = [r[0] for r in rows if r[ix['kind']] == 'translated' and int(r[ix['fdiv']]) and r[ix['fmax_lit']] == '0']
    check(f'{os.path.basename(snap)}: every translated function with an fdiv holds the EE saturation literal 0x7F7FFFFF (dc_ee_divf)',
          not bad, bad[:5])
gen = glob.glob('build/vu1/gen/*.c') + glob.glob('build/vu0/gen/*.c')
if gen:
    import re
    allsq = [m for f in gen for m in re.findall(r'sqrtf\((\w*)', open(f).read())]
    check(f'generated VU code: every sqrtf is sqrtf(fabsf(..)) ({len(allsq)} sites; VU SQRT/RSQRT/ESQRT use |x|)',
          allsq and all(x == 'fabsf' for x in allsq), sorted(set(allsq)))
for p in sorted(glob.glob(os.path.join('build-abi', 'fpsem', '*3600.tsv'))):
    t = os.path.basename(p); hdr, rows = R.load_probe(p)
    check(f'{t}: arithmetic ran under RM=01 / DN=1 only (rm_near 0, dn_off 0), no div0 / res_inf / sqrt_neg',
          hdr.get('fp_ops', 0) > 0 and all(hdr.get(k, 0) == 0 for k in ('rm_near', 'dn_off', 'div0', 'res_inf', 'sqrt_neg')),
          {k: hdr.get(k) for k in ('fp_ops', 'rm_near', 'dn_off', 'div0', 'res_inf', 'sqrt_neg')})
    if any(k.startswith('d_') for k in hdr) or any(r[1].startswith('d_') for r in rows):   # reference-model tables
        z = ('d_div', 'd_sqrt', 'd_rnd', 'd_den', 'd_cmp', 'd_cvt', 'd_vec')
        check(f'{t}: no executed op deviates from the EE in the fixed classes or in a branch ({", ".join(z)} all 0)',
              all(hdr.get(k, 0) == 0 for k in z), {k: hdr.get(k) for k in z if hdr.get(k)})

# 6 inline FSQRT == newlib sqrtf (the linked machine code), bit for bit, on |x|
import struct
elf = next((e for e in [os.path.join('build', 'unleashed' + '.elf')] + sorted(glob.glob(os.path.join('build-abi', 'fpsem', 'gdi_*', 'game_*.elf')),
                                                                         key=os.path.getmtime, reverse=True) if os.path.exists(e)), None)
if elf:
    b, secs = S.elf_sections(elf)
    sym = {}
    for l in subprocess.run(['sh-elf-readelf', '-sW', elf], capture_output=True, text=True).stdout.splitlines():
        p = l.split()
        if len(p) >= 8 and p[7] == '___ieee754_sqrtf': sym = (int(p[1], 16), int(p[2], 0))
    def rd(a, n):
        for nm, sa, off, sz, fl in secs:
            if sa and sa <= a < sa + sz and nm != '.bss': return b[off + a - sa:off + a - sa + n]
    a, sz = sym; code = rd(a, sz)
    words = {struct.unpack_from('<I', code, i)[0] for i in range(0, sz - 3, 2)}
    data = sorted(v for v in words if any(sa and sa <= v < sa + s2 and not fl & 4 and nm != '.bss' for nm, sa, off, s2, fl in secs))
    cf = os.path.join(O, 'ieee754_sqrtf.txt')
    with open(cf, 'w') as f:
        f.write(f'code {a:x} ' + ' '.join(f'{h:x}' for h in struct.unpack(f'<{sz // 2}H', code)) + '\n')
        for v in data: f.write(f'word {v:x} {struct.unpack("<I", rd(v, 4))[0]:x}\n')
    exe = os.path.join(O, 'sqrt_eq')
    r = subprocess.run(['tools/memguard.sh', '600', 'g++', '-O2', '-frounding-math', '-fno-math-errno', '-Wall', '-o', exe,
                        'tests/audit/fpsem/sqrt_eq.cpp'], capture_output=True, text=True)
    check('sqrt_eq.cpp builds (g++ -O2 -frounding-math -Wall, no warnings)', r.returncode == 0 and 'warning' not in r.stderr, r.stderr[-400:])
    if r.returncode == 0:
        r = subprocess.run([exe, cf], capture_output=True, text=True)
        for l in r.stdout.splitlines(): print('     ' + l)
        check(f'newlib __ieee754_sqrtf ({os.path.basename(elf)}, {sz} B, run on an SH-4 interpreter) == FSQRT bit for bit under RM=01 / DN=1 '
              'on |x| (all mantissas of 2 binades, every exponent, NaN / inf / negatives via fabsf); denormals: FSQRT 0 = EE',
              r.returncode == 0 and ' 0 unexplained differences' in r.stdout, (r.stdout + r.stderr)[-400:])
print(f'fpsem test: {len(FAILS)} failures')
sys.exit(1 if FAILS else 0)
