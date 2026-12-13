#!/usr/bin/env python3
"""Focused tests for the ABI audit (tools/audit) and the proposed fixes (tools/audit/patches).
Run: . ./env.sh && ~/src/venv/bin/python tests/audit/test_audit.py
Needs the original binary (orig/SLUS_218.46); compiler tests need sh-elf-g++ / the MW compiler (skipped otherwise);
tests over build-abi/ results need tools/audit/run_all.sh to have run.
The original-binary checks import rabbitizer (tools/argmask.py), installed only in ~/src/venv: under another interpreter
the script re-executes itself with ~/src/venv/bin/python (plain python3 failed sigshort / retabi / layout on import)."""
import os, sys, re, subprocess, struct, tempfile, shutil
try: import rabbitizer
except ImportError:
    _vp = os.path.expanduser('~/src/venv/bin/python')
    if os.path.exists(_vp) and not os.environ.get('TEST_AUDIT_VENV'):   # (a venv python's realpath is the system one)
        os.environ['TEST_AUDIT_VENV'] = '1'; os.execv(_vp, [_vp] + sys.argv)
    sys.exit('test_audit: needs rabbitizer (~/src/venv/bin/python)')
PORT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path[:0] = [os.path.join(PORT, 'tools', 'audit'), os.path.join(PORT, 'tools')]
import abi_link as L
ABI = os.path.join(PORT, 'build-abi')
FAILS = []
def check(name, ok, detail=''):
    print(('ok   ' if ok else 'FAIL ') + name + (f'  ({detail})' if detail and not ok else ''))
    if not ok: FAILS.append(name)
HAVE_CXX = shutil.which('sh-elf-g++') is not None

# 1. slot model used by the pass-through comparison (= mips2c.gcc_slots for translated callees)
import mips2c
check('gcc_slots matches mips2c', all(L.gcc_slots(L.ARGI[:n], w) == mips2c.gcc_slots(L.ARGI[:n], w)
      for n in range(9) for w in (set(), {'a1'}, {'a3'}, {'a0', 'a2'})))
check('gcc_int_slots: this + u64 + int = 4', L.gcc_int_slots('ili') == 4)
check('gcc_int_slots: 3 ints + u64 -> pad (6)', L.gcc_int_slots('iiil') == 6)
check('gcc_int_slots: hidden return + this = 2', L.gcc_int_slots('Ri') == 2)
check('n_float: f,d -> 3 FP regs', L.n_float('fd') == 3)

# 2. data-member pointer encoding (MW offset+1, null 0) -- the rule behind patches/force_bin_abi.patch row 003051A0
w = lambda a: L.word(a)
check('orig 0x305244: v0 = 1 (MW &C::a, offset 0 + 1)', w(0x305244) == 0x24020001)
check('orig 0x305268: v0 = 5 (MW &C::b, offset 4 + 1)', w(0x305268) == 0x24020005)
check('orig 0x305254 / 0x305278: a2 = v0 - 1', w(0x305254) == 0x2446FFFF and w(0x305278) == 0x2446FFFF)
OBJ = os.path.join(PORT, 'build', 'game', 'obj', 'gameplay', 'CameraControlParameter_SqRegisterClass_003051A0.cpp.o')
if HAVE_CXX and os.path.exists(OBJ):
    dis = subprocess.run(['sh-elf-objdump', '-d', '--no-show-raw-insn', OBJ], capture_output=True, text=True).stdout
    check('GCC build of 0x3051A0 passes offsets -1 / 3 (bug present while it is compiled from decomp)',
          'mov\t#-1,r6' in dis and 'mov\t#3,r6' in dis)
FB = os.path.join(PORT, 'src', 'game', 'force_bin.txt')
fb = {l.split()[0].upper() for l in open(FB) if l.strip() and not l.startswith('#')}
print(('info ' if '003051A0' not in fb else 'ok   ') + 'force_bin routes 003051A0 ' + ('(patch not applied yet)' if '003051A0' not in fb else ''))

# 3. MW probe facts the audit relies on (needs the MW compiler via wibo)
import mw_probe
if HAVE_CXX and os.path.exists(mw_probe.__file__) and os.path.isdir(os.path.join(L.REPO, 'tools', 'local', 'mwcps2')):
    td = tempfile.mkdtemp()
    try:
        md = mw_probe.mw_compile(mw_probe.PROBE, td); gd, _ = mw_probe.gcc_compile(mw_probe.PROBE, td)
        import elfo
        mv, gv = elfo.words(md, 'probe'), elfo.words(gd, 'probe')
        diff = {n for n, a, b in zip(mw_probe.NAMES, mv, gv) if a != b}
        check('MW vs GCC: only the known differences', diff == {'sizeof bf{u4,:0,u4}', 'sizeof {char;long double}',
              'sizeof {char;double}', 'sizeof {char;long long}', 'sizeof long', 'sizeof pmf'}, sorted(diff))
        check('MW data-member pointer = offset + 1', elfo.data_of(md, 'pdm') == b'\x05\0\0\0' and elfo.data_of(gd, 'pdm') == b'\x04\0\0\0')
        check('bitfield allocation identical (3 unions)', all(elfo.data_of(md, s) == elfo.data_of(gd, s) for s in ('ub1', 'ub9', 'ub10')))
    finally:
        shutil.rmtree(td)
else:
    print('skip MW probe (no compiler)')

# 4. results of the sweep (tools/audit/run_all.sh)
pe = os.path.join(ABI, 'passthru_exact.tsv')
if os.path.exists(pe):
    rows = [l.rstrip('\n').split('\t') for l in open(pe)][1:]
    own = {r[0] for r in rows if r[12] == '1' or r[13] == '1'}
    # known example from the brief: 0x1FA230 (family w4_local40_fill_then_use) calls 0x520CF0 with 1 argument while the
    # original 0x520CF0 reads a1 (argmask_def: 2 int registers)
    check('passthru_exact flags 001FA230 -> 00520CF0', any(r[0] == '001FA230' and r[4] == '00520CF0' for r in rows) or
          '001FA230' in {l.split()[0] for l in open(FB) if l.strip() and not l.startswith('#')}, [r for r in rows if r[0] == '001FA230'][:2])
    check('passthru_exact: every definite row has callee reads > passed', all(
        int(r[9]) > int(r[8]) or int(r[11]) > int(r[10]) or r[13] == '1' or r[12] == '0' for r in rows))
else:
    print('skip sweep-result tests (run tools/audit/run_all.sh)')
ds = os.path.join(ABI, 'dshadow.tsv')
if os.path.exists(ds):
    drows = [l.rstrip('\n').split('\t') for l in open(ds)][1:]
    bad = [r for r in drows if r[4].startswith('BUG') and r[4] != 'BUG gcc-vtable']
    check('dshadow: every decomp D_ definition is overridden by its absolute address (no private / named / reloc BUG)', not bad, bad[:3])
    vt = {a for r in drows if r[4] == 'BUG gcc-vtable' for a in re.findall(r'unit addrs ([0-9A-F]{8})', r[5])}
    fbp = os.path.join(PORT, 'tools', 'audit', 'patches', 'force_bin_1b7.patch')
    fbt = (open(FB).read() + (open(fbp).read() if os.path.exists(fbp) else ''))
    check('dshadow: every GCC-vtable unit is routed to bin2asm by force_bin.txt / force_bin_1b7.patch',
          all(re.search(r'^\+?' + a + r'\s', fbt, re.M) for a in vt), sorted(vt))

# 5. class 1 verified examples (original words; GCC objects of the current build when present)
check('orig 0x4FE8BC: caller sets a2 = 0x44 (64-bit sign-extended) for func_00538270', w(0x4FE8BC) == 0x24060044)
check('orig 0x538278 / 0x538280: func_00538270 stores a2 and a3 as 64-bit (sd)', w(0x538278) == 0xFC660018 and w(0x538280) == 0xFC670010)
O1 = os.path.join(PORT, 'build', 'game', 'obj', 'gameplay')
if HAVE_CXX and os.path.exists(os.path.join(O1, 't34_func_00538270.cpp.o')):
    d1 = subprocess.run(['sh-elf-objdump', '-d', '--no-show-raw-insn', os.path.join(O1, 't34_func_00538270.cpp.o')], capture_output=True, text=True).stdout
    check('GCC func_00538270 reads a = (r6, r7) (s64 in two slots)', 'mov.l\tr6,@(24,r4)' in d1 and 'mov.l\tr7,@(28,r4)' in d1)
    # The bug (decomp caller 0x4FE6E0 set r6 = 0x44 and never r7: high word of a = garbage) was fixed by routing the
    # caller to bin2asm (force_bin.txt class 1 row, passthru scan "passes iiil, callee reads def(iill)"): the linked
    # caller is the translated one, and mips2c passes the 64-bit a2 as (lo, hi) = (r6, r7), a3 as (lo, hi) after it.
    fbt1 = open(os.path.join(PORT, 'src', 'game', 'force_bin.txt')).read()
    ol = os.path.join(PORT, 'build', 'game', 'objs.list'); mc = os.path.join(PORT, 'build', 'game', 'mips2c', 'func_004FE6E0.cpp')
    objs1 = open(ol).read() if os.path.exists(ol) else ''
    t1 = open(mc).read() if os.path.exists(mc) else ''
    calls1 = re.findall(r'&func_00538270\)\(([^;]*)\);', t1)
    check('class 1 fixed: caller 0x4FE6E0 is force_bin-routed, linked translated (not t128 decomp), and every call passes a2 as '
          '(lo, hi) to func_00538270 (r6, r7)',
          re.search(r'^004FE6E0\s.*-> func_00538270', fbt1, re.M) is not None and '/bin2asm/asm/func_004FE6E0.cpp.o' in objs1
          and 't128_func_004FE6E0.cpp.o' not in objs1 and len(calls1) >= 1
          and all('(u32)r_a2, (u32)(r_a2 >> 32), (u32)r_a3' in c for c in calls1), calls1[:2] or 'no translated caller / build')
    if os.path.exists(os.path.join(O1, 't128_func_004FE6E0.cpp.o')):   # stale decomp object (no longer linked): the original bug, for reference
        d2 = subprocess.run(['sh-elf-objdump', '-d', '--no-show-raw-insn', os.path.join(O1, 't128_func_004FE6E0.cpp.o')], capture_output=True, text=True).stdout
        print('info decomp 0x4FE6E0 (not linked) sets r6 = 0x44 and never r7: '
              + str('mov\t#68,r6' in d2 and not re.search(r',r7\n', d2.split('mov\t#68,r6')[1].split('jsr')[0])))
check('orig 0x33BAE0: jal LoadNcpFilesFromArchive with a1 untouched since entry', w(0x33BAE0) == 0x0C088C4C and
      all(((w(a) >> 11) & 31) != 5 and ((w(a) >> 16) & 31) != 5 for a in range(0x33BAD0, 0x33BAE8, 4) if w(a) >> 26 == 0))
check('orig 0x223150: LoadNcpFilesFromArchive reads a1 (s1 = a1)', w(0x223150) == 0x00A0882D)

# 6. class 2: indirect calls to wide targets (tools/audit/patches/wide_indirect.patch)
check('orig vtable basic_streambuf 0x852E10: slot 6 = 0x2CD010, slot 10 = 0x2CCEF0', w(0x852E30) == 0x2CD010 and w(0x852E40) == 0x2CCEF0)
check('orig xsputn 0x2CCEF0: n is 64-bit (sd a2; slt at,v0,a2; ld)', w(0x2CCF0C) == 0xFFA60040 and w(0x2CCF24) == 0x0046082A and w(0x2CCF3C) == 0xDC500000)
check('orig CPlayerSpeed MI vtable 0x84C200 (delta -0x20): slot 13 = 0x17A780 (sd a1: 8-byte by value)',
      w(0x84C204) == 0xFFFFFFE0 and w(0x84C23C) == 0x17A780 and w(0x17A7A0) == 0xFFA50058)
wi = os.path.join(ABI, 'wide_indirect.txt')
PATCHES = os.path.join(PORT, 'tools', 'audit', 'patches')
def apply_stack(td, names):
    """apply proposed patches (in order) to the lead-file copies in td/ports. Tried on scratch copies, first success wins:
    (A) all apply forward; (B) the lead applied the stack: unwind it (reverse order) and re-apply; (C) per patch: forward,
    or skipped when it reverse-applies (applied) or when >= 90 % of its added lines are verbatim in the file (integrated
    by the lead and edited since). td ends up with the patched text. -> (ok, msg)"""
    def run(d, n, *a):
        return subprocess.run(['patch', '-p1', '-s', '-N', *a, '-d', d, '-i', os.path.join(PATCHES, n + '.patch')],
                              capture_output=True, text=True)
    def integrated(d, n):
        cur = None; tot = hit = 0; txt = {}
        for l in open(os.path.join(PATCHES, n + '.patch')).read().splitlines():
            if l.startswith('+++ '):
                cur = os.path.join(d, l[4:].split('\t')[0].split('/', 1)[1])
                txt[cur] = open(cur).read() if os.path.exists(cur) else ''
            elif l.startswith('+') and cur and len(l[1:].strip()) > 12:
                tot += 1; hit += l[1:].strip() in txt[cur]
        return bool(tot) and hit >= 0.9 * tot, f'{hit}/{tot}'
    def A(d):
        for n in names:
            r = run(d, n)
            if r.returncode: return f'{n}: ' + r.stdout + r.stderr
    def B(d):
        for n in reversed(names):
            if run(d, n, '-R', '--dry-run').returncode: return f'{n}: does not reverse-apply'
            run(d, n, '-R')
        return A(d)
    def C(d):
        notes = []
        for n in names:
            if run(d, n, '--dry-run').returncode == 0: run(d, n); continue
            if run(d, n, '-R', '--dry-run').returncode == 0: notes.append(f'{n} applied'); continue
            ok, frac = integrated(d, n)
            if not ok: return f'{n}: neither applies nor reverse-applies ({frac} added lines verbatim)'
            notes.append(f'{n} integrated by the lead with edits ({frac} added lines verbatim)')
        C.notes = notes
    errs = []
    for mode in (A, B, C):
        d = tempfile.mkdtemp(dir=td)
        shutil.copytree(os.path.join(td, 'ports'), os.path.join(d, 'ports'))
        e = mode(d)
        if e is None:
            shutil.rmtree(os.path.join(td, 'ports')); shutil.move(os.path.join(d, 'ports'), os.path.join(td, 'ports')); shutil.rmtree(d)
            return True, 'ok' + (f' ({"; ".join(C.notes)})' if mode is C else '')
        errs.append(f'{mode.__name__}: {e}'); shutil.rmtree(d)
    return False, ' | '.join(errs)
sys.path.insert(0, os.path.join(PORT, 'tests', 'audit'))
import patchstate as PS
def rd(rel):
    p = os.path.join(PORT, rel)
    return open(p, errors='replace').read() if os.path.exists(p) else ''
def file_frac(patch, rel):
    """share of a patch's significant added lines present verbatim in one tree file (patchstate's rule, per file)"""
    add = PS.targets(os.path.join(PATCHES, patch + '.patch')).get(rel, []); have = {l.strip() for l in rd(rel).splitlines()}
    return sum(a in have for a in add) / len(add) if add else 1.0
def wide_indirect_integrated():
    """wide_indirect.patch as the lead integrated it (b19: Makefile / gamelink lines edited since, so patch(1) fails):
    decided from the behaviour in the tree files. -> (ok, detail)"""
    mk, gl, ic = rd('Makefile'), rd('tools/gamelink.py'), rd('src/platform/dc_ps2k_intc.c')
    d = dict(rows=bool(rd('src/game/wide_indirect.txt').strip()),
             gen=re.search(r'gen_wide_ind\.py src/game/wide_indirect\.txt build/game/wide_ind\.c', mk) is not None,
             link=re.search(r'^GAME_LINK = .*build/game/wide_ind\.o', mk, re.M) is not None,
             dep=re.search(r'^build/game/objs\.list:.*src/game/wide_indirect\.txt', mk, re.M) is not None,
             rekey=re.search(r"if is_asm: deps \+= \[[^\]]*'wide_indirect\.txt'\)", gl, re.S) is not None,
             resolve_w='mips_resolve_w' in ic,
             mips2c=file_frac('wide_indirect', 'tools/mips2c.py') >= PS.THRESH)
    return all(d.values()), ' '.join(f'{k}={int(v)}' for k, v in d.items())
if os.path.exists(wi):
    rows2 = {l.split()[0]: l.split() for l in open(wi) if l.strip() and not l.startswith('#')}
    check('wide_indirect: xsputn row = 8 int, 8 float, wide a2, slot 10', rows2.get('func_002CCEF0', [])[1:5] == ['8', '8', 'a2', '10'])
    check('wide_indirect: CPlayerSpeed row = 2 int, wide a1, slot 13', rows2.get('func_0017A780', [])[1:5] == ['2', '0', 'a1', '13'])
    if HAVE_CXX:
        td = tempfile.mkdtemp()
        try:
            import gen_wide_ind
            c = os.path.join(td, 'w.c'); open(c, 'w').write(gen_wide_ind.gen(gen_wide_ind.rows(wi)))
            r = subprocess.run(['kos-cc', '-Os', '-Wall', '-Werror', '-Wno-unused-parameter', '-c', c, '-o', c + '.o'], capture_output=True, text=True)
            check('wide_ind.c compiles warning-free', r.returncode == 0, r.stderr[-300:])
            if r.returncode == 0:
                d = subprocess.run(['sh-elf-objdump', '-d', '--no-show-raw-insn', c + '.o'], capture_output=True, text=True).stdout
                ad = d.split('<_W_func_002CCEF0>:')[1].split('\n\n')[0]
                # universal (a0,a1,a2,a3,t0..t3) -> (a0,a1,a2_lo,a2_hi,a3,t0..t3): r4-r6 pass, r7 = dc_wide_hi[2], a3 -> stack 0
                check('adapter W_func_002CCEF0: r7 = dc_wide_hi[2], incoming r7 -> first stack slot',
                      'mov.l\t@(8,r1),r7' in ad and 'mov.l\tr7,@r15' in ad, ad[:400])
                nm = subprocess.run(['sh-elf-nm', c + '.o'], capture_output=True, text=True).stdout
                check('wide targets are weak references (no link-closure pull)', nm.count(' w _func_') == len(rows2))
            # patched mips2c: a slot-10 jalr site resolves through mips_resolve_w with hi(a2) only
            for f in ('tools/mips2c.py', 'tools/gamelink.py', 'Makefile', 'src/platform/dc_ps2k_intc.c', 'src/game/wide_indirect.txt'):
                if not os.path.exists(os.path.join(PORT, f)): continue
                os.makedirs(os.path.dirname(os.path.join(td, 'ports/dreamcast', f)), exist_ok=True)
                shutil.copy(os.path.join(PORT, f), os.path.join(td, 'ports/dreamcast', f))
            okp, msg = apply_stack(td, ['wide_indirect', 'ee_div'])   # ee_div is stacked on wide_indirect (mips2c.py)
            wint, wdet = wide_indirect_integrated()
            check('wide_indirect.patch applies to, or is integrated in, the current lead files (b19: integrated with edits; '
                  'behaviour: wide_indirect.txt -> wide_ind.o linked, asm units keyed on it, mips_resolve_w, mips2c rows)',
                  okp or wint, msg + ' | integrated: ' + wdet)
            src = os.path.join(L.REPO, 'src', 'asm', 'asm_v14_func_002C6520.cpp')
            env = dict(os.environ, MIPS2C_MASKS=os.path.join(PORT, 'build', 'game', 'argmask.txt'),
                       MIPS2C_FUNCS=os.path.join(PORT, 'build', 'game', 'funcaddrs.txt'))
            if (okp or wint) and os.path.exists(src) and os.path.exists(env['MIPS2C_MASKS']):
                out = os.path.join(td, 'o.cpp')   # patched copy when the stack applied, else the tree's (integrated) mips2c
                m2c = os.path.join(td, 'ports/dreamcast/tools/mips2c.py') if okp else os.path.join(PORT, 'tools', 'mips2c.py')
                r = subprocess.run([sys.executable, m2c, src, out], env=env, capture_output=True, text=True)
                t = open(out).read() if r.returncode == 0 else ''
                check(('patched' if okp else 'current') + ' mips2c: 0x2C6564 (slot 10) -> mips_resolve_w(jt, 0, hi(a2), 0)',
                      'mips_resolve_w((u32)r_jt, 0u, (u32)(r_a2 >> 32), 0u)' in t, r.stderr[-300:])
        finally:
            shutil.rmtree(td)
else:
    print('skip class 2 tests (run tools/audit/jalr_wide.py)')

# 7. class 5b: FPU rounding (tools/audit/patches/fpscr_round_zero.patch)
kb = os.environ.get('KOS_BASE', '/opt/toolchains/kos')
st = os.path.join(kb, 'kernel', 'arch', 'dreamcast', 'kernel', 'startup.S')
if os.path.exists(st):
    check('KOS boots with FPSCR 0x00040000 (RM = round to nearest)', 'Use 00040000 (DN=1)' in open(st).read())
pt = open(os.path.join(PATCHES, 'fpscr_round_zero.patch')).read()
check('fpscr patch sets RM=01 and DN=1 before dc_platform_init', '+    __builtin_sh_set_fpscr(__builtin_sh_get_fpscr() | 1u | (1u << 18));' in pt
      and pt.index('__builtin_sh_set_fpscr') < pt.index(' dc_platform_init();'))

# 8. class 5c: sqrtf of a negative value (tools/audit/patches/ee_sqrtf.patch)
check('orig Standard_SqSqrtf 0x3094F0 / 0x309528: sqrt.s (EE: sqrt(|x|))', (w(0x3094F0) & 0xFFE0003F) == 0x46000004 and (w(0x309528) & 0xFFE0003F) == 0x46000004)
OS = os.path.join(PORT, 'build', 'game', 'obj', 'gameplay', 'Standard_SqSqrtf_003094B0.cpp.o')
if HAVE_CXX and os.path.exists(OS):
    rel = subprocess.run(['sh-elf-objdump', '-r', OS], capture_output=True, text=True).stdout
    check('GCC Standard_SqSqrtf calls newlib _sqrtf (wrappable, NaN for x < 0 without the patch)', '_sqrtf' in rel)
sp = open(os.path.join(PATCHES, 'ee_sqrtf.patch')).read()
check('ee_sqrtf patch: GAME_WRAPS += sqrtf and __wrap_sqrtf = __real_sqrtf(fabsf(x))', '+GAME_WRAPS += sqrtf' in sp and
      '__real_sqrtf(__builtin_fabsf(x))' in sp)

# 9. EE float semantics (class 8): detector, division semantics, static scan
check('orig 0x635048 sqrt.s f2 then 0x63504C div.s f1,f1,f2 (unguarded normalise)', w(0x635048) == 0x46020084 and w(0x63504C) == 0x46020843)
check('orig 0x5183C8: vdiv Q, vf0w, vf31x (VU0 macro divide)', (w(0x5183C8) & 0x7FF) == 0x3BC)
check('orig 0xD905C/0xD9060: cvt.s.w then div.s 1.0/(float)global (decomp 0xD9040, fan-in 29)', w(0xD905C) == 0x46800020 and w(0xD9060) == 0x46000803)
fs = os.path.join(ABI, 'fdiv_sites.tsv')
if os.path.exists(fs):
    fr = [l.rstrip('\n').split('\t') for l in open(fs)][1:]
    check('fdiv_scan: 1444 div.s/rsqrt.s/vdiv/vrsqrt sites', len(fr) == 1444, len(fr))
    check('fdiv_scan: 0x63504C ranked unguarded normalise', any(r[6] == '0063504C' and r[1] == 'unguarded' and r[4] == 'normalise' for r in fr))
ser = os.path.join(ABI, 'fpu_run', 'serial.txt')
if os.path.exists(ser):
    st_ = open(ser, errors='replace').read()
    check('fpu_test ELF (flycast): 0 failures', 'FPUTEST DONE 0 failures' in st_)
    print('info fpu_test live traps: ' + ('EMU-NO-TRAP (emulator raises no FPU exceptions; needs SH-4 hardware)' if 'EMU-NO-TRAP' in st_ else 'taken'))
if HAVE_CXX:
    td = tempfile.mkdtemp()
    try:
        r = subprocess.run(['kos-cc', '-O2', '-Wall', '-Werror', '-I' + os.path.join(PORT, 'src'), '-c',
                            os.path.join(PORT, 'src', 'fpu', 'dc_fpu_ee.c'), '-o', os.path.join(td, 'f.o')], capture_output=True, text=True)
        check('src/fpu/dc_fpu_ee.c compiles warning-free', r.returncode == 0, r.stderr[-300:])
        for f in ('src/main.c', 'src/platform/dc_gs_pvr.c', 'Makefile', 'tools/mips2c.py', 'tools/gamelink.py', 'src/platform/dc_ps2k_intc.c',
                  'src/game/wide_indirect.txt'):
            if not os.path.exists(os.path.join(PORT, f)): continue
            os.makedirs(os.path.dirname(os.path.join(td, 'ports/dreamcast', f)), exist_ok=True)
            shutil.copy(os.path.join(PORT, f), os.path.join(td, 'ports/dreamcast', f))
        ok1, m1 = apply_stack(td, ['fpscr_round_zero', 'fpu_detect'])
        ok2, m2 = apply_stack(td, ['wide_indirect', 'ee_div'])
        ok = ok1 and ok2
        # b19: wide_indirect / ee_div are integrated with later edits (Makefile / gamelink lines extended, the mips2c
        # prelude made always_inline), so patch(1) no longer applies: decide from the behaviour of the tree files
        # (wide_indirect: wide_indirect_integrated; ee_div: div.s / rsqrt.s / vdiv / vrsqrt -> dc_ee_divf / dc_ee_rsqrtf,
        # and the prelude's semantics below)
        m2c_t = rd('tools/mips2c.py')
        ee_int = all(x in m2c_t for x in ("if mn == 'div.s': return f'{F(o[0])} = dc_ee_divf(", "if mn == 'rsqrt.s': return f'{F(o[0])} = dc_ee_rsqrtf(",
                                          "dc_vu0_q = dc_ee_divf(", "dc_vu0_q = dc_ee_rsqrtf(")) \
                 and re.search(r'^static inline (__attribute__\(\(always_inline\)\) )?f32 dc_ee_divf\(f32 a, f32 b\)', m2c_t, re.M) is not None
        wint2 = wide_indirect_integrated()[0]
        check('patch stack fpscr_round_zero -> fpu_detect, wide_indirect -> ee_div applies, or is integrated (b19: wide_indirect '
              'and ee_div by behaviour)', ok or (ok1 and wint2 and ee_int), m1 + ' / ' + m2 + f' | wide_indirect integrated {wint2}, ee_div integrated {ee_int}')
        if ok or (ok1 and wint2 and ee_int):
            t = open(os.path.join(td, 'ports/dreamcast/tools/mips2c.py')).read() if ok else m2c_t
            pre = re.compile(r'^static inline (?:__attribute__\(\(always_inline\)\) )?(f32|u32) (dc_ee_\w+)\(', re.M)
            i0 = next(m.start() for m in pre.finditer(t) if m.group(2) == 'dc_ee_f')
            i1 = next(m.start() for m in pre.finditer(t) if m.group(2) == 'dc_ee_rsqrtf')
            blk = t[i0:i1] + t[i1:].split('\n}\n', 1)[0] + '\n}\n'
            h = os.path.join(td, 'h.cpp')
            open(h, 'w').write('#include <cstdint>\n#include <cstring>\n#include <cmath>\n#include <cstdio>\ntypedef uint32_t u32; typedef float f32;\n' + blk + r"""
static u32 B(float f) { u32 u; memcpy(&u, &f, 4); return u; }
int main() { volatile float z = 0.0f, nz = -0.0f, one = 1.0f, m1 = -1.0f, big = 3e38f, tiny = 1e-3f, six = 6, three = 3, m2 = -2;
  u32 v[] = { B(dc_ee_divf(one, z)), B(dc_ee_divf(m1, z)), B(dc_ee_divf(z, z)), B(dc_ee_divf(nz, z)), B(dc_ee_divf(big, tiny)),
              B(dc_ee_divf(six, three)), B(dc_ee_rsqrtf(one, z)), B(dc_ee_rsqrtf(m2, z)), B(dc_ee_rsqrtf(one, m2 * m2)) };
  for (u32 x : v) printf("%08x\n", x); }
""")
            r = subprocess.run(['g++', '-O2', '-o', os.path.join(td, 'h'), h], capture_output=True, text=True)
            got = subprocess.run([os.path.join(td, 'h')], capture_output=True, text=True).stdout.split() if r.returncode == 0 else []
            check('ee_div semantics (host): x/0, -x/0, 0/0, -0/0, overflow, 6/3, rsqrt(1,0), rsqrt(-2,0), rsqrt(1,4)',
                  got == ['7f7fffff', 'ff7fffff', '7f7fffff', 'ff7fffff', '7f7fffff', '40000000', '7f7fffff', 'ff7fffff', '3f000000'], got or r.stderr[-200:])
            src = os.path.join(L.REPO, 'src', 'gameplay', 't87_func_00518310.cpp')
            env = dict(os.environ, MIPS2C_MASKS=os.path.join(PORT, 'build', 'game', 'argmask.txt'),
                       MIPS2C_FUNCS=os.path.join(PORT, 'build', 'game', 'funcaddrs.txt'))
            if os.path.exists(src) and os.path.exists(env['MIPS2C_MASKS']):
                out = os.path.join(td, 'v.cpp')
                r = subprocess.run([sys.executable, os.path.join(td, 'ports/dreamcast/tools/mips2c.py') if ok else os.path.join(PORT, 'tools', 'mips2c.py'),
                                    src, out], env=env, capture_output=True, text=True)
                check(('patched' if ok else 'current') + ' mips2c: vdiv at 0x5183C8 -> dc_ee_divf (sign-xor Fmax, was +Fmax only)',
                      r.returncode == 0 and 'dc_vu0_q = dc_ee_divf(dc_vu0_vf[0][3], dc_vu0_vf[31][0]);' in open(out).read(), r.stderr[-300:])
    finally:
        shutil.rmtree(td)

# 10. decomp divisions: EE division semantics in the GCC plugin (tools/audit/patches/mwret_eediv.patch)
r = subprocess.run([sys.executable, os.path.join(PORT, 'tests', 'audit', 'eediv', 'run.py')], capture_output=True, text=True)
check('eediv plugin test (tests/audit/eediv/run.py): patch, disassembly, host semantics, 0xD9040/0x5145D0/0x51A7E0',
      r.returncode == 0 and 'eediv: 0 failures' in r.stdout, '\n'.join(l for l in r.stdout.splitlines() if l.startswith('FAIL')) or r.stderr[-300:])
cost = os.path.join(PORT, 'build-abi', 'eediv', 'cost.tsv')
if os.path.exists(cost):
    rows = [l.rstrip('\n').split('\t') for l in open(cost)][1:]
    check('eediv_cost: every linked decomp unit compiled with the pass (no FAIL rows)', rows and all(r[1] != 'FAIL' for r in rows))

# 11. class 1b (decomp signatures dropping pass-through argument registers) and class 7 (data shadowing) focused tests
for t, tag in (('sigshort', 'sig_short: 0xE9C00 caught, classifier edge cases, force_bin_1b7.patch routes every OPEN harmful row'),
               ('dshadow_link', 'dshadow: two-TU link (plain D_ absolute, static D_ split), dshadow_rule.patch data_shadow()')):
    r = subprocess.run([sys.executable, os.path.join(PORT, 'tests', 'audit', t, 'run.py')], capture_output=True, text=True)
    check(f'{t} test: {tag}', r.returncode == 0 and f'{t}: 0 failures' in r.stdout,
          '\n'.join(l for l in r.stdout.splitlines() if l.startswith('FAIL')) or r.stderr[-300:])
mc = os.path.join(PORT, 'build-abi', 'matherrno', 'cost.tsv')
if os.path.exists(mc):   # measurement only (tools/audit/matherrno_cost.py): -fno-math-errno inlines every sqrtf call
    rows = [l.rstrip('\n').split('\t') for l in open(mc)]
    h = rows[0]; rows = rows[1:]
    col = lambda r, k: int(r[h.index(k)])
    check('matherrno_cost: -fno-math-errno leaves no sqrtf call (v1, v3) and does not grow .text',
          rows and all(col(r, 'v1_sqrtf_rel') == 0 and col(r, 'v3_sqrtf_rel') == 0 and col(r, 'v1_text') <= col(r, 'v0_text')
                       and col(r, 'v3_text') <= col(r, 'v2_text') for r in rows), rows[:2])

# 12. return-value ABI (docs/ABI_AUDIT.md section 11): f32 returns (fret.txt), f0 past labels, 64-bit native returns
r = subprocess.run([sys.executable, os.path.join(PORT, 'tests', 'audit', 'retabi', 'run.py')], capture_output=True, text=True)
check('retabi test: ret_abi.patch (FRET, f0_pass_after, f0 past labels, native_ret64) + ret_abi_forcebin.patch; 0x67B168 fr0, '
      'pass-through, 3e label / jump-table cases, byte-identical elsewhere',
      r.returncode == 0 and 'retabi: 0 failures' in r.stdout, '\n'.join(l for l in r.stdout.splitlines() if l.startswith('FAIL')) or r.stderr[-300:])

# 13. decomp layout fidelity (docs/ABI_AUDIT.md section 12): memory-access signature vs the original MIPS function
r = subprocess.run([sys.executable, os.path.join(PORT, 'tests', 'audit', 'layout', 'run.py')], capture_output=True, text=True)
check('layout test: analyser cases (0x504B80 memset, slots, switch tables, varying), memdump plugin, calibration on layout.tsv, '
      'layout_check.patch build-time warning, layout_forcebin.patch',
      r.returncode == 0 and 'layout: 0 failures' in r.stdout, '\n'.join(l for l in r.stdout.splitlines() if l.startswith('FAIL')) or r.stderr[-300:])

# 14. b8 force_bin rows (docs/ABI_AUDIT.md section 13): heap allocation sizes + executed low-confidence verdicts
pb8 = os.path.join(PORT, 'tools', 'audit', 'patches', 'abi_b8_forcebin.patch')
plf = os.path.join(PORT, 'tools', 'audit', 'patches', 'layout_forcebin.patch')
hc = os.path.join(PORT, 'build-abi', 'heap_confirmed.tsv')
hv = [l.rstrip('\n').split('\t') for l in open(hc) if l.strip() and not l.startswith('#')] if os.path.exists(hc) else []
hbug = {q[0] for q in hv if len(q) >= 3 and q[1] == 'bug'}
lv = os.path.join(PORT, 'build-abi', 'layout_confirmed.tsv')
lvr = [l.rstrip('\n').split('\t') for l in open(lv) if l.strip() and not l.startswith('#')] if os.path.exists(lv) else []
check('layout/heap verdicts: every executed low-confidence row of layout.tsv has a hand verdict',
      not [r for r in (l.rstrip('\n').split('\t') for l in open(os.path.join(PORT, 'build-abi', 'layout.tsv')).read().splitlines()[1:])
           if r[7] == 'linked' and r[4] == '1' and r[0] in ('varidx', 'inlined', 'partial', 'noorig') and r[10] == '-'],
      'see build-abi/layout.tsv') if os.path.exists(os.path.join(PORT, 'build-abi', 'layout.tsv')) else None
# tail-padding class: root-cause fix tools/audit/patches/mw_tailpad.patch (gamelink tailpad(); tests/audit/tailpad/run.py)
r = subprocess.run([sys.executable, os.path.join(PORT, 'tests', 'audit', 'tailpad', 'run.py')], capture_output=True, text=True)
check('tailpad test: mw_tailpad.patch applies, MW base-class layout (sp_counted_impl_p px_ 0x18, new 0x20), EBO / POD / aggregates '
      'unchanged, real unit 0x0F7610', r.returncode == 0 and 'tailpad: 0 failures' in r.stdout,
      '\n'.join(l for l in r.stdout.splitlines() if l.startswith('FAIL')) or r.stderr[-300:])
htp = {q[0] for q in hv if len(q) >= 3 and q[1] == 'tailpad'}
tpt = os.path.join(PORT, 'build-abi', 'tailpad.tsv')
if htp and os.path.exists(tpt):
    tpch = {l.split('\t')[2] for l in open(tpt) if l.rstrip('\n').endswith('\tchanged')}
    fbt = {l.split()[0].upper() for l in open(os.path.join(PORT, 'src', 'game', 'force_bin.txt')) if re.match(r'[0-9A-Fa-f]{8}\s', l)}
    check(f'tail-padding verdicts ({len(htp)}): every function is changed by the mw_tailpad rewrite (build-abi/tailpad.tsv) or is '
          f'translated from the binary ({len(htp & fbt)} in force_bin.txt)', htp - fbt <= tpch, sorted(htp - fbt - tpch)[:10])
tpr = os.path.join(PORT, 'build-abi', 'layout_tp.tsv')
if htp and os.path.exists(tpr):
    left = {l.split('\t')[1] for l in open(tpr) if l.split('\t')[0] == 'alloc-smaller'}
    check('after the mw_tailpad rewrite no tail-padding allocation is smaller than the original (build-abi/layout_tp.tsv)', not (htp & left), sorted(htp & left)[:10])
if hbug or os.path.exists(pb8):
    td = tempfile.mkdtemp()
    try:
        wd = os.path.join(td, 'w'); gd = os.path.join(wd, 'ports', 'dreamcast', 'src', 'game'); os.makedirs(gd)
        fb = os.path.join(gd, 'force_bin.txt'); shutil.copy(os.path.join(PORT, 'src', 'game', 'force_bin.txt'), fb)
        def listed(path): return {l.split()[0].upper() for l in open(path) if l.strip() and not l.startswith('#')}
        def adds(patch): return [l[1:].split()[0].upper() for l in open(patch) if l.startswith('+') and not l.startswith('+++') and l[1:].strip() and not l[1:].startswith('#')]
        if os.path.exists(plf) and not set(adds(plf)) <= listed(fb):   # b7 (layout_forcebin) first when not yet integrated
            subprocess.run(['git', 'apply', plf], cwd=wd, capture_output=True)
        r = subprocess.run(['git', 'apply', pb8], cwd=wd, capture_output=True, text=True) if os.path.exists(pb8) else None
        integrated = os.path.exists(pb8) and set(adds(pb8)) <= listed(os.path.join(PORT, 'src', 'game', 'force_bin.txt'))
        check('abi_b8_forcebin.patch applies after layout_forcebin.patch (or is integrated)', integrated or (r is not None and r.returncode == 0),
              r.stderr if r is not None else 'no patch')
        got = listed(fb) | (listed(os.path.join(PORT, 'src', 'game', 'force_bin.txt')) if integrated else set())
        check(f'abi_b8_forcebin: every confirmed heap bug ({len(hbug)}) is routed to bin2asm', hbug <= got, sorted(hbug - got))
        check('abi_b8_forcebin: adds only hand-confirmed bugs', set(adds(pb8)) <= (hbug | {q[0] for q in lvr if len(q) >= 3 and q[1] == 'bug'}) if os.path.exists(pb8) else True,
              sorted(set(adds(pb8)) - hbug) if os.path.exists(pb8) else '')
    finally:
        shutil.rmtree(td, ignore_errors=True)

# 15. record-layout equivalence (docs/ABI_AUDIT.md section 14): mwccps2 vs GCC records of every linked unit, mw_reclayout.patch
r = subprocess.run([sys.executable, os.path.join(PORT, 'tests', 'audit', 'recdiff', 'run.py')], capture_output=True, text=True)
check('recdiff test: DWARF 1 reader, rule probe per layout class (bit-fields, enums, empty / multiple / virtual bases, 64 / 128-bit, '
      'pack, zero-size), mw_reclayout rewrite, memdump T/U, verdicts', r.returncode == 0 and 'recdiff: 0 failures' in r.stdout,
      '\n'.join(l for l in r.stdout.splitlines() if l.startswith('FAIL')) or r.stderr[-300:])
rcl = os.path.join(PORT, 'build-abi', 'recdiff_class.tsv'); rcf = os.path.join(PORT, 'build-abi', 'recdiff_confirmed.tsv')
if os.path.exists(rcl):
    rrows = [l.rstrip('\n').split('\t') for l in open(rcl)][1:]
    rver = {(q[0], q[1]): q[2] for q in (l.rstrip('\n').split('\t') for l in open(rcf) if l.strip() and not l.startswith('#')) if len(q) >= 4} if os.path.exists(rcf) else {}
    check(f'record-layout diffs ({len(rrows)}): every one has a hand verdict (bug / harmless / fp)', all((q[0], q[1]) in rver for q in rrows),
          [(q[0], q[1]) for q in rrows if (q[0], q[1]) not in rver][:8])
    check('record-layout diffs: no bug verdict left without a fix (reclayout rewrite or force_bin)',
          all(v != 'bug' for v in rver.values()) or os.path.exists(os.path.join(PORT, 'tools', 'audit', 'patches', 'mw_reclayout.patch')),
          sorted(k for k, v in rver.items() if v == 'bug')[:8])
rpp = os.path.join(PORT, 'build-abi', 'recdiff_proposed.tsv')
if os.path.exists(rpp):
    left = [l for l in open(rpp)][1:]
    check(f'with mw_reclayout applied no record of a linked unit differs from mwccps2 in size / offsets (build-abi/recdiff_proposed.tsv)', not left, left[:5])
rap = os.path.join(PORT, 'build-abi', 'recdiff_align_proposed.tsv')
if os.path.exists(rap) and os.path.exists(rcl):
    inv = {(q[0], q[1]) for q in rrows if q[2] == 'align' and q[3] == 'pointer-only' and rver.get((q[0], q[1])) == 'harmless'}
    aleft = [tuple(l.split('\t')[:2]) for l in open(rap)][1:]
    check(f'with mw_reclayout the only alignof differences left ({len(aleft)}) are invisible packing with a harmless verdict', set(aleft) <= inv, sorted(set(aleft) - inv)[:5])

# 16. incoming stack-argument slots (docs/ABI_AUDIT.md section 15): audit plugin, binary scanner, mwret stack-arg pass
r = subprocess.run([sys.executable, os.path.join(PORT, 'tests', 'audit', 'stackarg', 'run.py')]
                   + (['--run'] if os.environ.get('STACKARG_RUN') else []), capture_output=True, text=True)
check('stackarg test: emulated stack bytes == crtl->args.size, site bytes / call kinds, scanner sees unpatched stores, '
      'the pass leaves none (STACKARG_RUN=1: flycast frame canaries)', r.returncode == 0 and 'stackarg test: 0 failures' in r.stdout,
      '\n'.join(l for l in r.stdout.splitlines() if l.startswith('FAIL')) or r.stderr[-300:])
sys.path.insert(0, os.path.join(PORT, 'tools', 'audit'))
import stackarg_audit as SAA
check('sh4_slots: int 5 / pair with r7 left / float 9 / aggregate / hidden return / double pairs',
      SAA.sh4_slots('iiiii') == (4, [None] * 4 + [0]) and SAA.sh4_slots('iiil') == (8, [None] * 3 + [0])
      and SAA.sh4_slots('iiili')[1] == [None, None, None, 0, None] and SAA.sh4_slots('f' * 9) == (4, [None] * 8 + [0])
      and SAA.sh4_slots('iiiiW') == (8, [None] * 4 + [0]) and SAA.sh4_slots('Riiii') == (4, [None] * 4 + [0])
      and SAA.sh4_slots('fdddd') == (8, [None] * 4 + [0]))
sab = os.path.join(PORT, 'build-abi', 'stackarg')   # newest audited snapshot (bNN with writers.tsv), b11 at minimum
snaps = sorted((int(d[1:]), d) for d in (os.listdir(sab) if os.path.isdir(sab) else []) if re.fullmatch(r'b\d+', d) and os.path.exists(os.path.join(sab, d, 'writers.tsv')))
sad = os.path.join(sab, snaps[-1][1] if snaps else 'b11')
swt = os.path.join(sad, 'writers.tsv')
if os.path.exists(swt):   # frame corruption: a store into a slot the shortest caller did not reserve
    wr = [l.rstrip('\n').split('\t') for l in open(swt)][1:]
    bad = [r[:3] for r in wr if 'corrupt' in '\t'.join(r) or (len(r) > 2 and r[2] == 'translated')]
    check(f'stack-slot writers ({os.path.basename(sad)}): no corrupt site, no translated writer (mips2c volatile stack params)', not bad, bad[:5])
if os.path.exists(os.path.join(sad, 'emul.tsv')):
    check('stackarg sweep: emulation == crtl->args.size for every swept definition', not open(os.path.join(sad, 'emul.tsv')).read().strip())
a9 = os.path.join(sad, 'args9.tsv')
if os.path.exists(a9):   # class B: decomp callees reading MW stack args 9+ (this / hidden result counted; variadic)
    rows9 = [l.rstrip('\n').split('\t') for l in open(a9)][1:]
    v9 = {r[1]: r[-1] for r in rows9}
    check('class B: every decomp callee that reads MW stack args 9+ and has a translated caller is force_bin-routed '
          f'(no ROUTE rows in {os.path.relpath(a9, PORT)})', not [r for r in rows9 if r[-1].startswith('ROUTE')],
          [r[:2] + r[-1:] for r in rows9 if r[-1].startswith('ROUTE')][:5])
    check('class B: the args9 callees (0x289BA0, 0x395F70, 0x3D6660, 0x1F3180) are routed (a decomp row says routed; once '
          'the build links them translated they have no row) and the variadic 0x15E530 reads no stack argument',
          all(v9.get(a, 'routed').startswith('routed') for a in ('00289BA0', '00395F70', '003D6660', '001F3180'))
          and v9.get('0015E530', '').startswith('safe: no read'), {a: v9.get(a) for a in ('00289BA0', '00395F70', '003D6660', '001F3180', '0015E530')})
sst = os.path.join(sad, 'sites.tsv')
if os.path.exists(sst):   # lost arguments: original caller set the register and the original callee reads it
    lost = set()
    for l in list(open(sst))[1:]:
        q = l.rstrip('\n').split('\t')
        if len(q) > 9 and any(f'{x}=set' in q[8] and f'{x}=mask' in q[9] for x in L.ARGI): lost.add(q[0])
    fba = {int(x.split()[0], 16) for x in open(os.path.join(PORT, 'src', 'game', 'force_bin.txt')) if re.match(r'[0-9A-Fa-f]{8}\s', x)}
    nms = L.load_names()
    check('stack-slot reads past the passed bytes: every callee with a lost argument (MIPS caller set the register, MIPS '
          'callee reads it) is force_bin-routed', all(L.addr_of(c, nms) in fba for c in lost), sorted(lost))
svf = os.path.join(PORT, 'build-abi', 'stackarg', 'fix_writers.tsv')
if os.path.exists(svf):
    left = [l for l in open(svf) if l.strip() and not l.startswith('#')]
    check('with the stack-arg pass no decomp accessor unit stores into an incoming slot (build-abi/stackarg/fix_writers.tsv)', not left, left[:5])

# 17. EE float semantics vs SH-4 IEEE (docs/ABI_AUDIT.md section 17): probe reference model, recursive-descent scan, report
r = subprocess.run([sys.executable, os.path.join(PORT, 'tests', 'audit', 'fpsem', 'run.py')], capture_output=True, text=True)
check('fpsem test: probe EE / SH7750 reference (x/0, inf*0, NaN patterns, fused madd, NaN compares, ftrc, sqrt), scan reach(), '
      'report join, snapshot / boot-table checks', r.returncode == 0 and 'fpsem test: 0 failures' in r.stdout,
      '\n'.join(l for l in r.stdout.splitlines() if 'FAIL' in l) or r.stderr[-300:])

# 18. translation failures (docs/ABI_AUDIT.md section 18): b18 census, xl_link.patch rules, xl_mips2c.patch units
r = subprocess.run([sys.executable, os.path.join(PORT, 'tests', 'audit', 'xlfail', 'run.py')], capture_output=True, text=True)
check('xlfail test: b18 census + classes, xl_link.patch rules (data names, C++ free functions, PMF fallback units compile), '
      'xl_mips2c.patch (40 units translate and compile)', r.returncode == 0 and 'xlfail test: 0 failures' in r.stdout,
      '\n'.join(l for l in r.stdout.splitlines() if 'FAIL' in l) or r.stderr[-300:])

# 19. data-only entry points + exit path (docs/ABI_AUDIT.md section 19): pmf_entries.patch data_entries, the b18 class
# census (tools/audit/pmf_census.py), SNDFI double relocation, exit_halt.patch
r = subprocess.run([sys.executable, os.path.join(PORT, 'tests', 'audit', 'pmf', 'run.py')], capture_output=True, text=True)
check('pmf test: data_entries (synthetic + real binary), 0x351C90 PMF thunk, b18 census (111 reachable unlinked), '
      'SNDFI double relocation, exit_halt.patch compiles', r.returncode == 0 and 'pmf test: 0 failures' in r.stdout,
      '\n'.join(l for l in r.stdout.splitlines() if 'FAIL' in l) or r.stderr[-300:])

# 20. code overlays (docs/ABI_AUDIT.md section 20): ovl_*.patch + fio_version.patch apply / integrated, loader and FILEIO
# version evidence, per-overlay SH-4 images, every main-code reference into an overlay region resolves, thunked main ELF
r = subprocess.run([sys.executable, os.path.join(PORT, 'tests', 'audit', 'ovl', 'run.py')], capture_output=True, text=True)
check('ovl test: overlay patches, loader + FILEIO "3100" evidence, DCO1 images, main-code overlay references resolve, thunks',
      r.returncode == 0 and 'ovl test: 0 failures' in r.stdout,
      '\n'.join(l for l in r.stdout.splitlines() if l.startswith('FAIL')) or r.stderr[-300:])

# 21. implicit argument forwarding (docs/ABI_AUDIT.md section 21): argmask_forwarder + force_bin_fwd patches, trampoline +
# registration evidence, ind_forwarder keeps exactly 0x1084F0 / 0x108500, mips2c loadMem passes the size with the rule
r = subprocess.run([sys.executable, os.path.join(PORT, 'tests', 'audit', 'fwd', 'run.py')], capture_output=True, text=True)
check('fwd test: register forwarders translated from the binary + 11 non-tail computed + 4 direct + 3 this-vcall (vptr at any this+K: DR NeParticle vfunc05 va 0x5) + 3 defined-register forwarders (+ 32 verified temporaries) (HEAP_ALLOC BAD 0x125A300; b22 vector::at; b23-b24 tea 0x74E02F86)',
      r.returncode == 0 and 'fwd test: 0 failures' in r.stdout,
      '\n'.join(l for l in r.stdout.splitlines() if l.startswith('FAIL')) or r.stderr[-300:])

# 22. game termination (docs/ABI_AUDIT.md section 22): game_abort.patch, abort / _exit / Exit / InitTLB evidence, the
# platform replacement compiles
r = subprocess.run([sys.executable, os.path.join(PORT, 'tests', 'audit', 'abort', 'run.py')], capture_output=True, text=True)
check('abort test: abort 0x67B560 / Exit 0x662B58 -> dc_game_abort / dc_game_exit (stg031 mtc0 in InitTLB 0x661F40)',
      r.returncode == 0 and 'abort test: 0 failures' in r.stdout,
      '\n'.join(l for l in r.stdout.splitlines() if l.startswith('FAIL')) or r.stderr[-300:])

# 23. zero-length one. container entries (docs/ABI_AUDIT.md section 23): afs_zero_entry.patch, FD610 / FD750 walker
# evidence, synthetic + whole raw AFS rebuild walks (HEAP_ALLOC BAD 0x8585916C)
r = subprocess.run([sys.executable, os.path.join(PORT, 'tests', 'audit', 'afsone', 'run.py')], capture_output=True, text=True)
check('afsone test: size-0 one. entries keep a zero slot (FD750 child count 0x20202065 -> new(0x8585916C))',
      r.returncode == 0 and 'afsone test: 0 failures' in r.stdout,
      '\n'.join(l for l in r.stdout.splitlines() if l.startswith('FAIL')) or r.stderr[-300:])
# 26. stack-argument callees called by another name (docs/ABI_AUDIT.md section 26): xargs_named.patch, 0x22D450 evidence,
# sweep of every translated stack-arg callee called from native decomp
r = subprocess.run([sys.executable, os.path.join(PORT, 'tests', 'audit', 'xargs', 'run.py')], capture_output=True, text=True)
check('xargs test: stack-arg callees called by a non-func_ name go through dc_xargs.c (0x22D450 args 9-10)',
      r.returncode == 0 and 'xargs test: 0 failures' in r.stdout,
      '\n'.join(l for l in r.stdout.splitlines() if l.startswith('FAIL')) or r.stderr[-300:])
# 28. data-window code pointers the link closure misses (docs/ABI_AUDIT.md section 28): gamelink_walked_tables.patch
# (record arrays walked by a pointer), 0x1F84C0 / GIM_SONIC_SPRING evidence, data_fnptr.py report (b25 FAULT pc 003fd670)
r = subprocess.run([sys.executable, os.path.join(PORT, 'tests', 'audit', 'datafn', 'run.py')], capture_output=True, text=True)
check('datafn test: walked record arrays link their function pointers (gimmick table 0x7BFE10, 0x3FD670)',
      r.returncode == 0 and 'datafn test: 0 failures' in r.stdout,
      '\n'.join(l for l in r.stdout.splitlines() if l.startswith('FAIL')) or r.stderr[-300:])
# 29. function addresses behind a NULL hole (data) or a split lui/addiu (code) (docs/ABI_AUDIT.md section 29):
# gamelink_fn_table_holes.patch, mips2c_fold_window.patch, CRI DVCI/MFCI +0x60 and func_00583120 evidence, data_fnptr
# FAIL table / code_fnaddr reports; section 33: mips2c_lui_flow.patch (no `&func_X + offset`), FAIL wild rows
r = subprocess.run([sys.executable, os.path.join(PORT, 'tests', 'audit', 'fnaddr', 'run.py')], capture_output=True, text=True)
check('fnaddr test: holed function tables (CRI cvFs +0x60) and far lui/addiu pairs (func_00583120) are linked and folded; '
      'no &func_X + offset (func_00190900 dtor, func_006FEE60 data)',
      r.returncode == 0 and 'fnaddr test: 0 failures' in r.stdout,
      '\n'.join(l for l in r.stdout.splitlines() if l.startswith('FAIL')) or r.stderr[-300:])
# 30. overlay functions reached only through a pointer (docs/ABI_AUDIT.md section 30): overlays_ptr_entries.patch,
# ENM_NIGH 0x8E6690 evidence (b28 0x3C `computed call to overlay code 008e6690, not resident`), ovl_fnset report
r = subprocess.run([sys.executable, os.path.join(PORT, 'tests', 'audit', 'ovlfn', 'run.py')], capture_output=True, text=True)
check('ovlfn test: overlay code pointers (formed, data, main data) are starts of the overlay function set (ENM_NIGH 0x8E6690)',
      r.returncode == 0 and 'ovlfn test: 0 failures' in r.stdout,
      '\n'.join(l for l in r.stdout.splitlines() if l.startswith('FAIL')) or r.stderr[-300:])
# 31. EE preemption across native waits (docs/ABI_AUDIT.md section 31): ee_preempt.patch, host model of
# dc_ps2k_thread.c (b29 DR hang: CRI server threads 3/4 woken by the INTC dispatcher starve), native_waits table
# 34. asynchronous preemption of a holder in game code (ee_async_preempt.patch; b36 title_idle / title_bgm hang: thread 2
# spinning in func_006A4F38 with a deferred SuspendThread): spin scenario, hangs without it, async coverage in every run
r = subprocess.run([sys.executable, os.path.join(PORT, 'tests', 'audit', 'eesched', 'run.py'), '--quick'], capture_output=True, text=True)
check('eesched test: wakes from IRQ / dispatcher preempt at poll points, native waits and asynchronously in game code; no pending outlives a poll point (b29) or a vblank in game code (b36)',
      r.returncode == 0 and 'eesched test: 0 failures' in r.stdout,
      '\n'.join(l for l in r.stdout.splitlines() if l.startswith('FAIL')) or r.stderr[-300:])

# patch state from the code content (tests/audit/patchstate.py): the eediv / layout / stackarg tests skip patch(1) when the
# lead has integrated a patch (combined mwret.cc: hunk context of one patch goes stale when another lands)
sys.path.insert(0, os.path.join(PORT, 'tests', 'audit'))
import patchstate as PS
with tempfile.TemporaryDirectory() as td:
    os.makedirs(os.path.join(td, 'tools'))
    pp = os.path.join(td, 'x.patch')
    open(pp, 'w').write('--- a/ports/dreamcast/tools/x.cc\n+++ b/ports/dreamcast/tools/x.cc\n@@ -1,2 +1,4 @@\n int a;\n+static int ee_on = 1;\n'
                        '+    if (ee_on) go ();\n+}\n int b;\n')
    open(os.path.join(td, 'tools', 'x.cc'), 'w').write('int a;\nint z;\n  static int ee_on = 1;\nint q;\n    if (ee_on) go ();\nint b;\n')
    i1 = PS.integrated(pp, td)[0]
    open(os.path.join(td, 'tools', 'x.cc'), 'w').write('int a;\nint b;\n')
    i2 = PS.integrated(pp, td)[0]
    check('patchstate: integrated = added lines present verbatim (moved, re-indented, lone braces ignored); absent = not',
          i1 and not i2, (i1, i2))
for n in ('mwret_eediv', 'mwret_stackarg', 'layout_check'):
    inte, frac, det = PS.integrated(os.path.join(PATCHES, n + '.patch'))
    print(('info ' if not inte else 'ok   ') + f'{n}.patch ' + ('integrated (' + det + ')' if inte else f'not integrated ({det}): the test applies it'))

print(f'{len(FAILS)} failures')
sys.exit(1 if FAILS else 0)
