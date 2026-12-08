#!/usr/bin/env python3
"""Translation-failure census test (docs/ABI_AUDIT.md section 18).
usage, from ports/dreamcast after `. ./env.sh`:  ~/src/venv/bin/python tests/audit/xlfail/run.py
  1 tools/audit/patches/xl_link.patch applies to (or is integrated in) tools/gamelink.py; its rules, imported from a
    patched copy (or the integrated gamelink):
      in_code / DATA_NAME_RE: func_008867F0, lbl_0086FF30, func_006FF200 are data (absolute symbols), code / overlay
      addresses are not; CFREE_RE: pointer / integer free functions alias, float / 64-bit / members do not;
      PMF_PH_RE: the family placeholder members.
  2 original binary: the data-address names are data in the code that uses them (0x31D500 passes 0x8867F0 as the
    __register_global_object chain node; 0x53B9D0 passes a2 == a3 == 0x86FF30), outside every code range.
  3 PMF fallback: the 5 family instances whose placeholders are not in the family table (0x325670, 0x325710, 0x3F1CC0,
    0x441AF0, 0x3C0C50) translate from the binary (bin2asm + mips2c) and compile with gamelink's command; the objects
    define func_ADDR and reference no placeholder.
  4 C++ free-function alias: in the b18 link the two mangled references resolve to C-linkage definitions.
  5 census of the b18 snapshot (build-abi/xlfail/b18, tools/audit/xlfail.py) and the expected effect of the patch.
  6 tools/audit/patches/xl_mips2c.patch applies to (or is integrated in) tools/mips2c.py; with it the 36 non-fragment
    failures of the whole-binary sweep (build-abi/xlfail/b18/sweep.tsv) and the 4 `la D_X` units that did not compile in
    b18 translate and compile with gamelink's command (tools/audit/xlunits.py).
Output: build-abi/xlfail/test/. Exit status 0 = all checks pass."""
import os, sys, re, subprocess, tempfile, shutil, struct, types, pickle, collections
PORT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
REPO = os.path.dirname(os.path.dirname(PORT))
os.chdir(PORT)
sys.path.insert(0, os.path.join(PORT, 'tools')); sys.path.insert(0, os.path.join(PORT, 'tests', 'audit')); sys.path.insert(0, os.path.join(PORT, 'tools', 'audit'))
import patchstate as PS
O = os.path.join('build-abi', 'xlfail', 'test'); os.makedirs(O, exist_ok=True)
FAILS = []
def check(name, ok, detail=''):
    print(('ok   ' if ok else 'FAIL ') + name + (f'  ({str(detail)[:300]})' if detail and not ok else ''))
    if not ok: FAILS.append(name)

# 1 patch + rules
pp = os.path.join('tools', 'audit', 'patches', 'xl_link.patch')
inte = PS.integrated(pp)[0]
td = tempfile.mkdtemp(prefix='xlfail')
try:
    if inte: gl_path = os.path.join(PORT, 'tools', 'gamelink.py')
    else:
        os.makedirs(os.path.join(td, 'ports', 'dreamcast', 'tools'))
        gl_path = os.path.join(td, 'ports', 'dreamcast', 'tools', 'gamelink.py')
        shutil.copy(os.path.join(PORT, 'tools', 'gamelink.py'), gl_path)
        r = subprocess.run(['patch', '-p1', '-s', '-d', td, '-i', os.path.abspath(pp)], capture_output=True, text=True)
        check('xl_link.patch applies to the current tools/gamelink.py', r.returncode == 0, r.stdout + r.stderr)
    check('xl_link.patch integrated or applied', inte or os.path.exists(gl_path))
    # the patched text runs as tools/gamelink.py (its paths are relative to __file__: xargs.h, build/, src/)
    G = types.ModuleType('gamelink_xl'); G.__file__ = os.path.join(PORT, 'tools', 'gamelink.py'); sys.modules['gamelink_xl'] = G
    exec(compile(open(gl_path).read(), G.__file__, 'exec'), G.__dict__)
    data_name = lambda s: bool(G.DATA_NAME_RE.fullmatch(s)) and not G.in_code(int(s[-8:], 16)) and not G.OVL_LO <= int(s[-8:], 16) < G.OVL_HI
    check('DATA_NAME_RE + in_code: func_008867F0, lbl_0086FF30, func_006FF200 -> absolute data symbols',
          all(data_name(s) for s in ('func_008867F0', 'lbl_0086FF30', 'func_006FF200')))
    check('DATA_NAME_RE + in_code: code (main text, island 0x83A100), overlay region and D_ names are not data names',
          not any(data_name(s) for s in ('func_002676B0', 'func_0083A100', 'func_0098A3F0', 'func_008DDA30', 'D_00872F58')))
    pos = {'_Z13func_002676B0PviS_': 'func_002676B0', '_Z13func_004E3970i': 'func_004E3970', '_Z13func_00100000v': 'func_00100000',
           '_Z13func_00100000PKcj': 'func_00100000'}
    neg = ['_Z13func_00100000f', '_Z13func_00100000Pvd', '_Z13func_00100000x', '_ZN7P9A286013func_009A2930Ev',
           '_Z13func_001000007CVector', '_Z12func_0010000i']
    check('CFREE_RE: pointer / integer parameter lists alias func_ADDR',
          all((m := G.CFREE_RE.fullmatch(s)) and m.group(1) == f for s, f in pos.items()), [s for s in pos if not G.CFREE_RE.fullmatch(s)])
    check('CFREE_RE: float, double, 64-bit, class-by-value parameters and members stay unresolved',
          not any(G.CFREE_RE.fullmatch(s) for s in neg), [s for s in neg if G.CFREE_RE.fullmatch(s)])
    ph = ['_ZN9W10PmfObj18W10PMF_T1_00325670Ev', '_ZN9W15PmfObj33GimEvilShutter_BeginEndEvilActionEv',
          '_ZN16W15PmfT_00441AF042GimSonicFerrisWheel_TryStartExternalTakeOnEf']
    check('PMF_PH_RE: family placeholder members match, ordinary members do not',
          all(G.PMF_PH_RE.match(s) for s in ph) and not G.PMF_PH_RE.match('_ZN7CPlayer3fooEv') and not G.PMF_PH_RE.match('_ZN11CC_008DD380C1Ev'))
    src = open(gl_path).read()
    check('srcs_for: bin2asm only for code addresses (force_bin / bin_fallback and the no-source path)',
          'return [(gen_path(a), None)] if in_code(a) else []' in src and 'if not srcs and in_code(a) and BIN2ASM' in src
          and '0x000D0000 <= a < 0x008CEA00 and BIN2ASM' not in src)
    check('syms.ld: absolute data symbols written, removed from the trap list',
          "f.write(f'_{s} = 0x{a:08X};\\n')" in src and '| set(absdata)' in src)
finally:
    shutil.rmtree(td, ignore_errors=True)

# 2 original binary
slus = os.path.join(REPO, 'orig', 'SLUS_218.46')
if os.path.exists(slus):
    elf = open(slus, 'rb').read()
    w = lambda a: struct.unpack_from('<I', elf, 0x200 + a - 0xD0000)[0]
    def regval(f, n, reg):   # lui reg / addiu reg,reg pairs in [f, f+n): last value formed
        v = {}
        for a in range(f, f + n, 4):
            x = w(a); op, rs, rt, imm = x >> 26, (x >> 21) & 31, (x >> 16) & 31, x & 0xFFFF
            if op == 0x0F: v[rt] = imm << 16
            elif op == 0x09 and rs == rt and rt in v: v[rt] = (v[rt] + (imm - 0x10000 if imm & 0x8000 else imm)) & 0xFFFFFFFF
        return v.get(reg)
    check('0x31D500: a2 = 0x8867F0 (destructor-chain node) at the call to __register_global_object 0x539F80',
          regval(0x31D544, 0x1C, 6) == 0x8867F0 and w(0x31D558) >> 26 == 3 and (w(0x31D558) & 0x3FFFFFF) << 2 == 0x539F80)
    check('0x53B9D0: a2 == a3 == 0x86FF30 (decomp D_0086FF30 / lbl_0086FF30), j 0x539FB0',
          regval(0x53B9D0, 0x24, 6) == 0x86FF30 and regval(0x53B9D0, 0x24, 7) == 0x86FF30)
    sys.path.insert(0, os.path.join(PORT, 'tools'))
    import gamelink as GL
    check('0x8867F0, 0x86FF30, 0x6FF200 lie outside every code range (gamelink CODE_RANGES)',
          not any(lo <= a < hi for a in (0x8867F0, 0x86FF30, 0x6FF200) for lo, hi in GL.CODE_RANGES))
else:
    print('info original SLUS_218.46 missing: section 2 skipped')

# 3 PMF fallback units translate and compile
try:
    import bin2asm, mips2c
    os.environ.setdefault('MIPS2C_FUNCS', os.path.join('build', 'game', 'funcaddrs.txt'))
    os.environ.setdefault('MIPS2C_MASKS', os.path.join('build', 'game', 'argmask_eff.txt'))
    os.environ.setdefault('MIPS2C_TRACE', '1'); os.environ.setdefault('MIPS2C_ARGSP', 'sel')
    mips2c.pool_init()
    import gamelink as GL
    m2c = list(getattr(GL, 'M2C_FLAGS', []))
    for a in (0x325670, 0x325710, 0x3F1CC0, 0x441AF0, 0x3C0C50):
        s = os.path.join(O, f'func_{a:08X}.asm.cpp'); c = os.path.join(O, f'func_{a:08X}.cpp'); o = os.path.join(O, f'func_{a:08X}.o')
        open(s, 'w').write(bin2asm.asm_text(a))
        rc, msg = mips2c.pool_job(s, c)
        ok = rc == 0
        if ok:
            r = subprocess.run(['tools/memguard.sh', '600', GL.CXX] + GL.FLAGS + m2c + [c, '-o', o], capture_output=True, text=True)
            ok = r.returncode == 0; msg = r.stderr[-300:]
        if ok:
            nmo = subprocess.run(['sh-elf-nm', o], capture_output=True, text=True).stdout
            ok = f' T _func_{a:08X}' in nmo and not re.search(r'W\d+Pmf', nmo); msg = nmo[-300:]
        check(f'PMF fallback: func_{a:08X} from the binary translates, compiles (gamelink FLAGS + M2C_FLAGS), defines itself, no placeholder', ok, msg)
except ImportError as e:
    print(f'info rabbitizer missing ({e}): section 3 skipped (run with ~/src/venv/bin/python)')

# 4 C++ free functions in b18
snap = os.path.join('build-abi', 'xlfail', 'b18')
if os.path.exists(os.path.join(snap, 'nmcache.pickle')):
    nmc = pickle.load(open(os.path.join(snap, 'nmcache.pickle'), 'rb'))
    objs = [l.strip() for l in open(os.path.join(snap, 'units.lst')) if l.strip()]
    T = {s[1:] for o in objs if o in nmc for t, s in nmc[o][1] if t == 'T'}
    U = {s[1:] for o in objs if o in nmc for t, s in nmc[o][1] if t == 'U'}
    sys.path.insert(0, os.path.join(PORT, 'tools'))
    cf = sorted(s for s in U if s.startswith('_Z13func_'))
    check('b18: every _Z13func_ reference (2) has a C-linkage definition to alias',
          len(cf) == 2 and all(re.match(r'_Z13(func_[0-9A-F]{8})', s).group(1) in T for s in cf), cf)

    # 5 census + expected effect
    r = subprocess.run([sys.executable, 'tools/audit/xlfail.py', snap, '--tsv', os.path.join(O, 'xlfail_b18.tsv')], capture_output=True, text=True)
    print('\n'.join('     ' + l for l in r.stdout.splitlines()[:16]))
    rows = [l.rstrip('\n').split('\t') for l in open(os.path.join(O, 'xlfail_b18.tsv'))][1:]
    C = collections.Counter(x[3] for x in rows)
    check('b18 census: 143 unit failures, 102 rescued by bin2asm, 41 final, 101 trap stubs',
          'xlfail ' in r.stdout and '143 unit failures (102 rescued by the bin2asm fallback, 41 final), 101 trap stubs' in r.stdout, r.stdout[:300])
    check('b18 census: every failed / trapped symbol has a class and a region (final 41 + traps 101, overlapping symbols once)',
          101 <= len(rows) <= 142 and all(x[3] and x[2] for x in rows), len(rows))
    fixed = {x[0] for x in rows if x[3].startswith(('func_/lbl_ name for a DATA', 'func_ name for a DATA', 'C++-mangled', 'family PMF', 'bin2asm on data'))}
    ovl = {x[0] for x in rows if x[2].startswith('ovl')}
    rest = {x[0] for x in rows} - fixed - ovl
    print(f'     expected with xl_link.patch: {len(fixed)} symbols resolved (data names, C++ free functions, PMF instances), '
          f'{len(ovl)} overlay-region symbols left for the overlay link, other: {sorted(rest)}')
    check('xl_link.patch covers every non-overlay class except the data-only switch-case fragment func_00682298',
          rest == {'func_00682298'}, sorted(rest))
else:
    print('info build-abi/xlfail/b18 snapshot missing: sections 4-5 skipped')
# 6 xl_mips2c.patch: the translator-side classes of the whole-binary sweep translate and compile
mp = os.path.join('tools', 'audit', 'patches', 'xl_mips2c.patch')
minte = PS.integrated(mp)[0]
td = tempfile.mkdtemp(prefix='xlm2c')
try:
    m2c = None
    if not minte:
        os.makedirs(os.path.join(td, 'ports', 'dreamcast', 'tools'))
        shutil.copy(os.path.join(PORT, 'tools', 'mips2c.py'), os.path.join(td, 'ports', 'dreamcast', 'tools', 'mips2c.py'))
        r = subprocess.run(['patch', '-p1', '-s', '-d', td, '-i', os.path.abspath(mp)], capture_output=True, text=True)
        check('xl_mips2c.patch applies to the current tools/mips2c.py', r.returncode == 0, r.stdout + r.stderr)
        m2c = os.path.join(td, 'ports', 'dreamcast', 'tools', 'mips2c.py')
    # sweep failures of the current mips2c (build-abi/xlfail/b18/sweep.tsv) except the 0xE4BEC switch-case fragment, and the
    # four decomp asm units whose `la D_X` output did not compile in b18 (undeclared D_ symbol -> bin2asm fallback)
    sw = [l.split('\t') for l in open(os.path.join('build-abi', 'xlfail', 'b18', 'sweep.tsv')).read().splitlines()[1:]]
    units = [u for k, u, st, *_ in sw if st == 'fail' and 'E4BEC' not in u]
    units += ['src/gameplay/u08_func_00539B80.cpp', 'src/gameplay/t125_func_0033FCD0.cpp',
              'src/gameplay/CPlayerSpeedPosturePluginOnWater_vfunc00_002E0B10.cpp', 'src/gameplay/u01_func_000D7960.cpp']
    r = subprocess.run([sys.executable, 'tools/audit/xlunits.py'] + (['--mips2c', m2c] if m2c else []) + [os.path.join(O, 'm2c')] + units,
                       capture_output=True, text=True)
    bad = [l for l in r.stdout.splitlines() if not l.startswith(('ok ', 'xlunits:'))]
    print('     ' + (r.stdout.strip().splitlines() or ['(no output)'])[-1])
    check(f'xl_mips2c: {len(units)} units (@labels, D_ operands, la D_, pcpyh, padduw / move) translate and compile',
          r.returncode == 0 and len(units) == 40, bad[:4] or r.stderr[-300:])
finally:
    shutil.rmtree(td, ignore_errors=True)
print(f'xlfail test: {len(FAILS)} failures')
sys.exit(1 if FAILS else 0)
