#!/usr/bin/env python3
"""Focused test for the return-value ABI audit (docs/ABI_AUDIT.md section 11, tools/audit/ret_abi.py) and its patches
(tools/audit/patches/ret_abi.patch, ret_abi_forcebin.patch, written by tools/audit/ret_patch.py).
Checks, on copies of the CURRENT lead files (nothing in the port tree is modified):
  * both patches apply; the patched mips2c.py / gamelink.py compile; src/game/fret.txt is created;
  * float returns: 0x67B168 (`lui t7,0x7F80; jr ra; mtc1 t7,f0` = +inf) and 0x67B4B8 (`j atan2f`) translate to u32
    returning r_v0 with the current mips2c (f0 dropped; the SH-4 object never writes fr0) and to f32 returning f0,
    fr0 written / the tail callee's fr0 assigned, with the patched one;
  * pass-through (`jal X .. jr ra` with f0 intact in an fret function) and f0 read past a label (plain and
    jump-table function, class 3e) assign f0 from the call only with the patched mips2c;
  * the patched mips2c is byte-identical on executed translated functions the patch must not touch;
  * native_ret64 (gamelink 'w' rule): s64 / long long true, MW `long` false, family instance blocks cut by marker,
    the 4 currently dropped rows keep their drop (argmask_eff unchanged); GCC returns long long in r0:r1;
  * ret_abi helpers: v0 provenance of the dropped rows, gcc_ret on synthetic objects, hidden_ok cases;
  * the audit outputs: fret / forcebin proposals cover every open row of build-abi/ret_abi.tsv.
usage: . ./env.sh; tools/memguard.sh 1000 ~/src/venv/bin/python tests/audit/retabi/run.py"""
import os, re, sys, subprocess, tempfile, shutil, pickle, importlib.util, py_compile
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(os.path.dirname(HERE)))
sys.path.insert(0, os.path.join(PORT, 'tools')); sys.path.insert(0, os.path.join(PORT, 'tools', 'audit'))
import ret_abi as R   # imports mips2c (M), bin2asm (B), abi_link (L)
import gamelink as G
M, B = R.M, R.B
ABI = os.path.join(PORT, 'build-abi'); PATCHES = os.path.join(PORT, 'tools', 'audit', 'patches')
FAILS = []
ORIG_F0RA = r'''def f0_read_after(body, i):
    """True if f0 is read after the call at body[i] before being written (float return)."""
    for kind, mn, ops in body[i + 2:i + 40]:
        if kind != 'ins': return False
        if mn in BRANCH: return False
        if mn == 'c1' and ops:   # undecoded sqrt.s fd, ft
            imm = num(ops[0])
            if (imm >> 16) & 31 == 0: return True
            if (imm >> 6) & 31 == 0: return False
            continue
        fo = [o for o in ops if re.fullmatch(r'\$?f\d+', o)]
        if not fo: continue
        writes = mn not in ('swc1', 'mfc1') and not mn.startswith('c.') and not mn.endswith('a.s')
        reads = fo[1:] if writes else fo
        if mn in ('madda.s', 'mula.s', 'adda.s', 'msuba.s', 'suba.s'): reads = fo
        if 'f0' in [F(x) for x in reads]: return True
        if writes and F(fo[0]) == 'f0': return False
    return False

'''   # tools/mips2c.py before ret_abi.patch (git d20b3277): the baseline when a later lead edit superseded the hunk


def check(name, ok, detail=''):
    print(('ok   ' if ok else 'FAIL ') + name + ('' if ok or not detail else '  -- ' + str(detail)[:300]))
    if not ok: FAILS.append(name)


def load(path, name):
    sp = importlib.util.spec_from_file_location(name, path); m = importlib.util.module_from_spec(sp); sp.loader.exec_module(m)
    return m


def tr(mod, a, td):
    """translate the original function at a (bin2asm text, as gamelink's bin2asm units) -> C++ text | None"""
    src = os.path.join(td, f'func_{a:08X}.cpp'); open(src, 'w').write(B.asm_text(a))
    dst = src + f'.{mod.__name__}.cpp'
    try: mod.translate_file(src, dst)
    except Exception as e: return None
    return open(dst).read()


def fbody(txt, a):
    m = re.search(r'extern "C" \w+ func_%08X\(.*?\n}\n' % a, txt, re.S)
    return m.group(0) if m else ''


def compile_(txt, td, tag, extra=()):
    src = os.path.join(td, tag + '.cpp'); obj = os.path.join(td, tag + '.o'); open(src, 'w').write(txt)
    r = subprocess.run([G.CXX] + G.FLAGS + list(extra) + [src, '-o', obj], capture_output=True, text=True)
    return obj if r.returncode == 0 else None, r.stderr


def disasm(obj, sym):
    d = subprocess.run(['sh-elf-objdump', '-d', '--no-show-raw-insn', obj], capture_output=True, text=True).stdout
    m = re.search(r'<_' + re.escape(sym) + r'>:\n(.*?)(?:\n\n|\Z)', d, re.S)
    return [l.split('\t', 1)[1].strip() for l in m.group(1).splitlines() if '\t' in l] if m else []


def writes(ins, reg):
    """instructions whose destination (last operand, objdump `! comment` stripped) is reg"""
    return [t for t in ins if len(t.split(None, 1)) == 2 and t.split('!')[0].split(None, 1)[1].split(',')[-1].strip()
            in ((reg,) if reg != 'fr0' else ('fr0', 'dr0')) and not t.startswith(('cmp', 'tst', 'fcmp'))]


def assigns_f0_from(txt, x):
    return bool(re.search(r'\bf0 = [^;]*func_%08X\b' % x, txt))


def main():
    td = tempfile.mkdtemp(prefix='retabi')
    try:
        # ---- patches apply to copies of the current lead files
        def tree(name):   # copy of the port files mips2c / gamelink read (../src/game/*.txt, ../../../config/symbols.txt)
            wd = os.path.join(td, name); pd = os.path.join(wd, 'ports', 'dreamcast')
            os.makedirs(os.path.join(pd, 'tools')); os.makedirs(os.path.join(pd, 'src', 'game')); os.makedirs(os.path.join(wd, 'config'))
            for rel in ('tools/mips2c.py', 'tools/gamelink.py', 'src/game/force_bin.txt', 'src/game/wide_indirect.txt', 'src/game/fret.txt'):
                if os.path.exists(os.path.join(PORT, rel)): shutil.copy(os.path.join(PORT, rel), os.path.join(pd, rel))
            shutil.copy(os.path.join(PORT, '..', '..', 'config', 'symbols.txt'), os.path.join(wd, 'config', 'symbols.txt'))
            return wd, pd
        wd, pd = tree('w')     # patched view
        wd0, pd0 = tree('w0')  # pre-patch view (baseline)
        pa = os.path.join(PATCHES, 'ret_abi.patch'); pf = os.path.join(PATCHES, 'ret_abi_forcebin.patch')
        cur_m = open(os.path.join(PORT, 'tools', 'mips2c.py')).read(); cur_g = open(os.path.join(PORT, 'tools', 'gamelink.py')).read()
        applied = ('FRET = set()' in cur_m and 'def f0_pass_after(' in cur_m and 'def native_ret64(' in cur_g
                   and os.path.exists(os.path.join(PORT, 'src', 'game', 'fret.txt')))
        if not applied:
            os.remove(os.path.join(pd, 'src', 'game', 'fret.txt')) if os.path.exists(os.path.join(pd, 'src', 'game', 'fret.txt')) else None
            r1 = subprocess.run(['git', 'apply', pa], cwd=wd, capture_output=True, text=True)
            check('ret_abi.patch applies to the current tools/mips2c.py + tools/gamelink.py (+ new src/game/fret.txt)', r1.returncode == 0, r1.stderr)
            r2 = subprocess.run(['git', 'apply', pf], cwd=wd, capture_output=True, text=True)
            check('ret_abi_forcebin.patch applies to the current src/game/force_bin.txt', r2.returncode == 0, r2.stderr)
            if r1.returncode or r2.returncode: return 1
            base_ok = True
        else:
            # integrated (b6, merged by hand with src/prof/patches/mips2c_trace_argsp.patch): the current files are the
            # patched view; the baseline = current mips2c with each ret_abi hunk inverted (ret_patch.py replacement pairs)
            print('     ret_abi.patch already integrated: functional checks run on the current mips2c.py / gamelink.py / fret.txt')
            if os.path.exists(pa) and open(os.path.join(PORT, 'src', 'game', 'fret.txt')).read() != open(os.path.join(ABI, 'fret.txt')).read():
                r1 = subprocess.run(['git', 'apply', pa], cwd=wd, capture_output=True, text=True)   # audit's fret.txt refresh
                check('ret_abi.patch (src/game/fret.txt refresh) applies to the current fret.txt', r1.returncode == 0, r1.stderr)
            import ret_patch as RP
            pairs = []; RP_rep = RP.rep
            RP.rep = lambda s_, a_, b_: (pairs.append((a_, b_)), s_)[1]
            try: RP.mips2c(''); 
            finally: RP.rep = RP_rep
            base = cur_m; miss = []; sup = []
            for a_, b_ in reversed(pairs):
                if base.count(b_) == 1: base = base.replace(b_, a_); continue
                # superseded by a later lead edit that keeps the hunk (b15: f0_read_after also reads the delay slot of the
                # next branch / call): the baseline gets the whole pre-ret_abi function back
                m_ = re.search(r'^def f0_read_after\(body, i\):\n.*?(?=^\S)', base, re.S | re.M)
                if (a_.lstrip().startswith('"""True if f0 is read after the call') and m_ and 'Labels do not end the' in m_.group(0)
                        and "if kind == 'label': continue" in m_.group(0)):
                    base = base[:m_.start()] + ORIG_F0RA + base[m_.end():]; sup.append('f0_read_after'); continue
                # a pure insertion whose context the lead edited since (b19: `BZERO = True` between WRET and FRET): the
                # inserted lines are present once each -> the baseline drops them
                al, bl = a_.splitlines(True), b_.splitlines(True)
                ins = [l for l in bl if l not in al]
                if [l for l in bl if l in al] == al and ins and all(base.count(l) == 1 for l in ins):
                    for l in ins: base = base.replace(l, '', 1)
                    sup.append('inserted lines, context edited: ' + ins[0].strip()[:40]); continue
                miss.append(b_.strip().splitlines()[0][:70] if b_.strip() else '?')
            check(f'integrated mips2c carries every ret_abi hunk ({len(pairs) - len(miss) - len(sup)}/{len(pairs)} verbatim'
                  + (f', superseded keeping it: {", ".join(sup)}' if sup else '') + ')', not miss, miss)
            base_ok = not miss
            open(os.path.join(pd0, 'tools', 'mips2c.py'), 'w').write(base)
            fbc = {l.split()[0].upper() for l in open(os.path.join(PORT, 'src', 'game', 'force_bin.txt')) if l.strip() and not l.startswith('#')}
            prop = {l.split()[0] for l in open(os.path.join(ABI, 'ret_abi_forcebin.txt')) if l.strip() and not l.startswith('#')}
            check(f'current force_bin.txt lists every ret_abi proposal ({len(prop)})', prop <= fbc, sorted(prop - fbc))
        for rel in ('tools/mips2c.py', 'tools/gamelink.py'):
            try: py_compile.compile(os.path.join(pd, rel), doraise=True); ok = True; err = ''
            except py_compile.PyCompileError as e: ok = False; err = e
            check(f'patched {rel} compiles', ok, err)
        fret_p = os.path.join(pd, 'src', 'game', 'fret.txt')
        fr = {l.split()[0] for l in open(fret_p) if l.strip() and not l.startswith('#')}
        check('src/game/fret.txt (patched view) = build-abi/fret.txt', open(fret_p).read() == open(os.path.join(ABI, 'fret.txt')).read())
        exe = R.load_exec()
        for a in (0x67B168, 0x67B4B8, 0x333270, 0x18B3B0):
            check(f'fret.txt lists func_{a:08X}' + (' (executed)' if a in exe else ''), f'func_{a:08X}' in fr)
        # ---- current vs patched mips2c
        M2 = load(os.path.join(pd, 'tools', 'mips2c.py'), 'mips2c_ret')
        M0 = load(os.path.join(pd0, 'tools', 'mips2c.py'), 'mips2c_base') if (applied and base_ok) else M
        if applied and not base_ok: print('info baseline mips2c not reconstructible: "current mips2c" checks use the integrated file')
        # integrated: the bug side is the pre-ret_abi baseline rebuilt from the current file, the fix side is the tree's mips2c
        CUR, PAT = ('baseline (pre-ret_abi) mips2c', 'integrated mips2c') if applied and base_ok else ('current mips2c', 'patched mips2c')
        CURO, PATO = ('baseline object', 'integrated object') if applied and base_ok else ('current object', 'patched object')
        for m_ in (M0, M2): m_.load_tables()
        check('patched mips2c loads FRET from src/game/fret.txt', len(M2.FRET) >= len(fr) and 'func_0067B168' in M2.FRET, len(M2.FRET))
        o1 = tr(M0, 0x67B168, td); o2 = tr(M2, 0x67B168, td)
        check(f'{CUR}: func_0067B168 (+inf in f0) defined u32, returns (u32)r_v0 (f0 dropped)',
              o1 and 'extern "C" u32 func_0067B168(' in o1 and 'return (u32)r_v0;' in fbody(o1, 0x67B168), fbody(o1 or '', 0x67B168)[:200])
        check(f'{PAT}: func_0067B168 defined f32, returns f0',
              o2 and 'extern "C" f32 func_0067B168(' in o2 and 'return f0;' in fbody(o2, 0x67B168), fbody(o2 or '', 0x67B168)[:200])
        ob1, e1 = compile_(o1 or '', td, 'b168_cur'); ob2, e2 = compile_(o2 or '', td, 'b168_pat')
        check('both translations compile with the gamelink translated-unit flags', ob1 and ob2, e1 + e2)
        if ob1 and ob2:
            i1 = disasm(ob1, 'func_0067B168'); i2 = disasm(ob2, 'func_0067B168')
            check(f'SH-4: {CURO} never writes fr0 (native callers read garbage)', i1 and not writes(i1, 'fr0'), i1)
            check(f'SH-4: {PATO} writes fr0 before rts', i2 and writes(i2, 'fr0') and 'rts' in i2, i2)
        o1 = tr(M0, 0x67B4B8, td); o2 = tr(M2, 0x67B4B8, td)
        x = None
        mm = re.search(r'\bj\s+(func_[0-9A-F]{8})', B.asm_text(0x67B4B8)); x = int(mm.group(1)[5:], 16) if mm else None
        check('0x67B4B8 is a tail jump (`j atan2f` alias)', x is not None, B.asm_text(0x67B4B8)[:200])
        check(f'{CUR}: func_0067B4B8 u32, the tail callee f0 not assigned',
              o1 and 'extern "C" u32 func_0067B4B8(' in o1 and not assigns_f0_from(fbody(o1, 0x67B4B8), x), fbody(o1 or '', 0x67B4B8)[:300])
        check(f'{PAT}: func_0067B4B8 f32, f0 = tail callee, returns f0',
              o2 and 'extern "C" f32 func_0067B4B8(' in o2 and assigns_f0_from(fbody(o2, 0x67B4B8), x) and 'return f0;' in fbody(o2, 0x67B4B8),
              fbody(o2 or '', 0x67B4B8)[:300])
        ob, e = compile_(o2 or '', td, 'b4b8_pat')
        check('patched func_0067B4B8 compiles; GCC keeps the callee fr0 to rts', ob and R.gcc_ret(ob, 'func_0067B4B8', 'fr0') == 'accidental', e)
        # ---- pass-through and label cases from the original call sites
        sites = pickle.load(open(os.path.join(ABI, 'ret_sites.pickle'), 'rb'))['sites']
        def first(pred, want_exec=True):
            cands = [s for s in sites if pred(s)]
            cands.sort(key=lambda s: (not (s[0] in exe), s[0], s[1]))
            for s in cands[:40]:
                a1, a2 = tr(M0, s[0], td), tr(M2, s[0], td)
                if a1 and a2: return s, a1, a2
            return None, None, None
        s, a1, a2 = first(lambda s: s[2] == 'jal' and s[6] and not s[3] and f'func_{s[0]:08X}' in fr and not s[8]
                          and 0xD0000 <= s[0] < 0x6FF1E4)
        check('pass-through example found (fret function, `jal X .. jr ra` with f0 intact)', s is not None)
        if s:
            print(f'     pass-through: func_{s[0]:08X} -> func_{s[1]:08X}{" (executed)" if s[0] in exe else ""}')
            check(f'{CUR}: pass-through callee f0 not assigned (stale f0 returned)', not assigns_f0_from(a1, s[1]))
            check(f'{PAT}: f32 definition, f0 = callee at the call', assigns_f0_from(a2, s[1]) and f'extern "C" f32 func_{s[0]:08X}(' in a2)
        for jt in (False, True):
            s, a1, a2 = first(lambda s: s[2] == 'jal' and (s[3] == 2 or (jt and s[3] == 1)) and bool(s[8]) == jt)
            tag = 'jump-table function' if jt else 'label between call and read'
            check(f'class 3e example found ({tag})', s is not None)
            if s:
                print(f'     3e {tag}: func_{s[0]:08X} -> func_{s[1]:08X}{" (executed)" if s[0] in exe else ""}')
                check(f'{CUR} drops the callee f0 ({tag})', not assigns_f0_from(a1, s[1]))
                check(f'{PAT} assigns f0 from the call ({tag})', assigns_f0_from(a2, s[1]))
        # ---- regression: functions the patch must not change
        bad = {s[0] for s in sites if s[2] == 'j' or s[3] == 2 or (s[3] == 1 and s[8]) or (s[6] and not s[3])}
        cand = sorted({s[0] for s in sites} - bad, key=lambda a: (a not in exe, a))
        cand = [a for a in cand if f'func_{a:08X}' not in fr][:60]
        same = diff = 0; dl = []
        for a in cand:
            a1, a2 = tr(M0, a, td), tr(M2, a, td)
            if a1 is None and a2 is None: continue
            if a1 == a2: same += 1
            else: diff += 1; dl.append(f'{a:08X}')
        check(f'{PAT} byte-identical to {CUR} on untouched functions ({same} compared)', same >= 20 and diff == 0, dl)
        # ---- gamelink native_ret64 ('w' kept for a 64-bit native return)
        gt = open(os.path.join(pd, 'tools', 'gamelink.py')).read()
        m = re.search(r"^RET64_RX = .*?(?=^def unit_class)", gt, re.S | re.M)
        check('patched gamelink defines native_ret64 and uses it in the w-drop condition',
              m is not None and 'and not native_ret64(ss[0], int(p[0][5:], 16), names)' in gt)
        if m:
            ns = dict(G.__dict__); exec(m.group(0), ns); nr = ns['native_ret64']
            p = os.path.join(td, 'syn.cpp')
            def t(text, inst=None, a=0x123450):
                open(p, 'w').write(text); return nr((p, inst), a, {'Foo_Bar': 0x123460})
            check('native_ret64: extern "C" s64 func_X(', t('extern "C" s64 func_00123450(void) { return 1; }'))
            check('native_ret64: unsigned long long func_X(', t('extern "C" unsigned long long func_00123450(int a) { return a; }'))
            check('native_ret64: named function (symbols.txt name) s64 Foo_Bar(', t('s64 Foo_Bar(int a) { return a; }', None, 0x123460))
            check('native_ret64: MW long return stays 32-bit (long64 leaves return types)', not t('extern "C" long func_00123450(void) { return 1; }'))
            check('native_ret64: s32 / pointer / void are not 64-bit',
                  not t('extern "C" s32 func_00123450(void);\nextern "C" s64 *func_00123450x(void);\nvoid func_00123450y(void);'))
            fam = ('/* SLUS_218.46 0x00123450 */\n#if FAMILY_INSTANCE == 0\nextern "C" s32 func_00123450(void) { return 0; }\n#endif\n'
                   '/* SLUS_218.46 0x00123460 */\n#if FAMILY_INSTANCE == 1\nextern "C" s64 func_00123460(void) { return 0; }\n#endif\n')
            check('native_ret64: family instance blocks are cut by marker (instance 0 s32, instance 1 s64)',
                  not t(fam, 0, 0x123450) and t(fam, 1, 0x123460))
            by_addr, names, sdk = G.index()
            w = {int(l.split()[0][5:], 16) for l in open(os.path.join(ABI, 'argmask_w.txt')) if l.rstrip().endswith(' w')}
            we = {int(l.split()[0][5:], 16) for l in open(os.path.join(ABI, 'argmask_eff.txt')) if l.rstrip().endswith(' w')}
            dropped = sorted(w - we)
            res = {f'{a:08X}': nr(by_addr[a][0], a, names) for a in dropped if by_addr.get(a)}
            check(f'native_ret64 false for the {len(dropped)} rows b5 drops (argmask_eff unchanged by the rule)',
                  len(res) == len(dropped) and not any(res.values()), res)
        obj, e = compile_('extern "C" long long w64(void) { return 0x7FFFFFFFFFFFFFFFLL; }\n'
                          'extern "C" long l32(void) { return 0x7FFFFFFFL; }\n', td, 'll')
        if obj:
            iw = disasm(obj, 'w64'); il = disasm(obj, 'l32')
            check('GCC SH-4 returns long long in r0:r1 (both written)', writes(iw, 'r0') and writes(iw, 'r1'), iw)
            check('GCC SH-4 returns long in r0 only (32-bit)', writes(il, 'r0') and not writes(il, 'r1'), il)
        else: check('long long probe compiles', False, e)
        # ---- ret_abi helpers
        for a, want in ((0x2CFDB0, '64'), (0xEAF00, '32'), (0xE3200, '32')):
            got = R.v0_prov(a); check(f'v0_prov(0x{a:X}) = {want}', got == want, got)
        obj, e = compile_('extern "C" int g(void);\nextern "C" void f(void) { g(); }\n'
                          'extern "C" void h(int *p) { *p = 1; }\nextern "C" int k(void) { g(); return 3; }\n', td, 'gr')
        if obj:
            check("gcc_ret: void wrapper ending in a call keeps the callee r0 -> 'accidental'", R.gcc_ret(obj, 'f', 'r0') == 'accidental')
            check("gcc_ret: no call -> 'garbage'", R.gcc_ret(obj, 'h', 'r0') == 'garbage')
            check("gcc_ret: r0 written after the last call -> 'garbage'", R.gcc_ret(obj, 'k', 'r0') == 'garbage')
        else: check('gcc_ret probe compiles', False, e)
        check('hidden_ok(0x190210): a0 saved in s1, forwarded to a later call (CVector return)', R.hidden_ok(0x190210) is True)
        # f0 read in the delay slot of the next branch / call (class 3f, mips2c b15): `jal X; nop; jal Y; mov.s $f12, $f0`
        ds = lambda *tail: [('ins', 'jal', ['func_00100000']), ('ins', 'nop', []), ('ins', 'daddu', ['a0', 's0', 'zero'])] + list(tail)
        check('f0_read_lab: read in the next call\'s delay slot = 3, in the next branch\'s slot = 3, slot writes f0 = 0, plain read = 1, '
              'read after the next call = 0',
              R.f0_read_lab(ds(('ins', 'jal', ['func_00200000']), ('ins', 'mov.s', ['f12', 'f0'])), 0) == 3
              and R.f0_read_lab(ds(('ins', 'beqz', ['v0', 'L1']), ('label', 'L0'), ('ins', 'swc1', ['f0', '0x8(sp)'])), 0) == 3
              and R.f0_read_lab(ds(('ins', 'jal', ['func_00200000']), ('ins', 'mov.s', ['f0', 'f2'])), 0) == 0
              and R.f0_read_lab(ds(('ins', 'mov.s', ['f12', 'f0'])), 0) == 1
              and R.f0_read_lab(ds(('ins', 'jal', ['func_00200000']), ('ins', 'nop', []), ('ins', 'mov.s', ['f12', 'f0'])), 0) == 0)
        frb = {l.split()[0] for l in open(os.path.join(ABI, 'fret.txt')) if l.strip() and not l.startswith('#')}
        check('fret.txt (audit) lists the delay-slot-only translated callees func_0018AF10 / func_0054F320',
              {'func_0018AF10', 'func_0054F320'} <= frb)
        check('hidden_ok(0x54B7D0): stores through a0+0x20 (matrix return)', R.hidden_ok(0x54B7D0) is True)
        check('hidden_ok(0x16E260): a0 overwritten before any store / call -> False', R.hidden_ok(0x16E260) is False)
        # ---- audit outputs
        rows = [l.rstrip('\n').split('\t') for l in open(os.path.join(ABI, 'ret_abi.tsv')).read().splitlines()[1:]]
        prop = {l.split()[0] for l in open(os.path.join(ABI, 'ret_abi_forcebin.txt')) if l.strip() and not l.startswith('#')}
        fb2 = {l.split()[0].upper() for l in open(os.path.join(pd, 'src', 'game', 'force_bin.txt')) if l.strip() and not l.startswith('#')}
        k4 = {'002CFDB0', '0018B3B0', '00525A30', '00537AE0'}   # proposed, or routed already (integrated: ret_abi proposes 0)
        check(f'patched force_bin.txt lists every proposal ({len(prop)}) and 002CFDB0, 0018B3B0, 00525A30, 00537AE0',
              prop <= fb2 and k4 <= (prop | fb2), sorted((prop | k4) - fb2))
        op = [r for r in rows if r[11] in ('open', 'mismatch', 'truncates a real upper half')]
        unc = [r[:4] for r in op if not ((r[10] == 'force_bin callee' and r[3] in prop) or (r[10] == 'force_bin caller' and r[1] in prop)
                                         or (r[10] == 'force_bin' and r[3] in prop))]
        check(f'every open row of ret_abi.tsv ({len(op)}) is covered by a force_bin proposal', not unc, unc)
        ff = [r[:4] for r in rows if r[11] == 'fixed by fret' and f'func_{r[3]}' not in fr]
        check('every "fixed by fret" row names a callee listed in fret.txt', not ff, ff[:5])
        check('class 4 (hidden result pointer): no open row', not [r for r in rows if r[0] == '4' and r[11] == 'open'])
        check('class 2: no native caller declares a 64-bit return of a translated u64 function', not [r for r in rows if r[0] == '2' and r[11] != 'ok'])
    finally:
        shutil.rmtree(td, ignore_errors=True)
    print(f'retabi: {len(FAILS)} failures')
    return 1 if FAILS else 0


if __name__ == '__main__':
    sys.exit(main())
