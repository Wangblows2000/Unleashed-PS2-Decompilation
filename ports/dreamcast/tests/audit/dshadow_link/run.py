#!/usr/bin/env python3
"""Two-TU link test for decomp data shadowing (docs/ABI_AUDIT.md class 7, tools/audit/dshadow.py).
tu_a.cpp (a decomp unit) DEFINES D_00871234 (plain global), D_00871238 (file-static), a function-local static and a
GCC vtable; tu_b.cpp only references them. Both compile with gamelink's decomp command, tu_a gets gamelink's post-step
(objcopy --weaken-symbol for every plain _D_XXXXXXXX it defines, the rule copied from tools/gamelink.py and checked to
be present there), and they link against a syms.ld that assigns the absolute addresses, like the game link.
Checks: the plain definition resolves to 0x00871234 from BOTH units (literal pools hold the absolute address); the
file-static one splits (tu_a keeps a private copy, tu_b gets 0x00871238); dshadow.classify flags exactly the split /
private / vtable cases. Then the proposed gamelink rule (tools/audit/patches/dshadow_rule.patch): it applies to the current tools/gamelink.py,
and its data_shadow() (executed from the patched text) flags exactly the file-static D_, the class-static D_ and the GCC
vtable of tu_a, routing the unit to bin2asm; tu_b and a placeholder class CD_000D02D0 are not flagged.
usage: . ./env.sh; ~/src/venv/bin/python tests/audit/dshadow_link/run.py"""
import os, re, sys, subprocess, tempfile, shutil, struct
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(os.path.dirname(HERE)))
sys.path.insert(0, os.path.join(PORT, 'tools')); sys.path.insert(0, os.path.join(PORT, 'tools', 'audit'))
import gamelink as G
import dshadow
FAILS = []
def check(name, ok, detail=''):
    print(('ok   ' if ok else 'FAIL ') + name + ('' if ok or not detail else '  -- ' + str(detail)[:300]))
    if not ok: FAILS.append(name)

TU_A = r'''
extern "C" {
int D_00871234 = 5;                 /* plain definition: must bind to the absolute address */
static int D_00871238 = 7;          /* file-static: private copy (split state) */
int *a_plain(void) { D_00871234 = 9; return &D_00871234; }
int *a_static(void) { D_00871238 = 3; return &D_00871238; }
}
struct Single { int v; Single(); };
Single *inst(void) { static Single s; return &s; }   /* function-local static */
struct Poly { virtual ~Poly(); int x; };
void poly_use(Poly *);
Poly::~Poly() { poly_use(this); }                    /* the dtor stores GCC's vptr: _ZTV4Poly emitted (as in w16_dt_vbase_*) */
struct K { static int D_00871240; };
int K::D_00871240 = 1;                               /* class static named D_: mangled _ZN1K10D_00871240E (private) */
struct CD_000D02D0 { static int cnt; };
int CD_000D02D0::cnt = 2;                            /* placeholder class name containing D_: NOT a D_ object */
int *a_mangled(void) { return &K::D_00871240 + CD_000D02D0::cnt; }
'''
TU_B = r'''
extern "C" int D_00871234;
extern "C" int D_00871238;
extern "C" int *b_plain(void) { return &D_00871234; }
extern "C" int *b_static(void) { return &D_00871238; }
'''

def main():
    gl = open(os.path.join(PORT, 'tools', 'gamelink.py')).read()
    check("gamelink weakens every plain _D_XXXXXXXX a decomp object defines (rule mirrored here)",
          "re.match(r'^_D_[0-9A-F]{8}$', l.split()[-1])" in gl and "[f'--weaken-symbol={w}' for w in dsyms]" in gl)
    td = tempfile.mkdtemp(prefix='dshadow')
    try:
        objs = []
        for name, src in (('tu_a', TU_A), ('tu_b', TU_B)):
            p = os.path.join(td, name + '.cpp'); open(p, 'w').write(src); o = p[:-4] + '.o'
            r = subprocess.run([G.CXX] + G.FLAGS + G.DECOMP_FLAGS + [p, '-o', o], capture_output=True, text=True)
            check(f'{name} compiles with the decomp command', r.returncode == 0, r.stderr)
            # gamelink compile_one post-step (D_XXXXXXXX storage lives in the PS2 data window)
            nm = subprocess.run(['sh-elf-nm', '--defined-only', o], capture_output=True, text=True).stdout.splitlines()
            dsyms = [l.split()[-1] for l in nm if re.match(r'^_D_[0-9A-F]{8}$', l.split()[-1])]
            subprocess.run(['sh-elf-objcopy'] + [f'--weaken-symbol={w}' for w in dsyms] + [o], check=True)
            objs.append(o)
        open(os.path.join(td, 'syms.ld'), 'w').write('_D_00871234 = 0x00871234;\n_D_00871238 = 0x00871238;\n')
        open(os.path.join(td, 'link.ld'), 'w').write('SECTIONS { .text 0x8c010000 : { *(.text*) } .rodata : { *(.rodata*) } '
                                                     '.data : { *(.data*) } .bss : { *(.bss*) *(COMMON) } /DISCARD/ : { *(.eh_frame) } }\n')
        elf = os.path.join(td, 't.elf')
        r = subprocess.run(['sh-elf-ld', '-EL', '-m', 'shlelf', '-e', '_b_plain', '-T', os.path.join(td, 'link.ld'), '--unresolved-symbols=ignore-all',
                            '-o', elf] + objs + [os.path.join(td, 'syms.ld')], capture_output=True, text=True)
        check('two-TU link with syms.ld succeeds', r.returncode == 0, r.stderr)
        if r.returncode: return 1
        sy = {}
        for l in subprocess.run(['sh-elf-nm', elf], capture_output=True, text=True).stdout.splitlines():
            p = l.split()
            if len(p) == 3: sy.setdefault(p[2], []).append((int(p[0], 16), p[1]))
        check('plain D_00871234 = 0x00871234 in the linked image', sy.get('_D_00871234') == [(0x00871234, 'A')], sy.get('_D_00871234'))
        locs = [v for v, t in sy.get('_D_00871238', [])]
        check('file-static D_00871238: private copy in tu_a + absolute 0x00871238 for tu_b (split)',
              0x00871238 in locs and any(v >= 0x8c010000 for v in locs), locs)
        # what each function's literal pool really holds (the address the code dereferences)
        dis = subprocess.run(['sh-elf-objdump', '-d', elf], capture_output=True, text=True).stdout
        def pool(fn):
            body = dis.split(f'<_{fn}>:')[1].split('\n\n')[0]
            words = re.findall(r'^\s*[0-9a-f]+:\s+([0-9a-f]{2}) ([0-9a-f]{2})\s', body, re.M)
            b = bytes(int(x, 16) for pair in words for x in pair)
            return {struct.unpack_from('<I', b, i)[0] for i in range(0, len(b) - 3, 2)}
        check('a_plain (defining TU) and b_plain (referencing TU) both use 0x00871234',
              0x00871234 in pool('a_plain') and 0x00871234 in pool('b_plain'))
        check('a_static uses its private copy, b_static uses 0x00871238 (the bug dshadow must flag)',
              0x00871238 not in pool('a_static') and 0x00871238 in pool('b_static'))
        # the classifier on tu_a's own definitions
        fin = {n: v[0][0] for n, v in sy.items()}
        got = {}
        for l in subprocess.run(['sh-elf-nm', objs[0]], capture_output=True, text=True).stdout.splitlines():
            p = l.split()
            if len(p) == 3 and p[1] in dshadow.DATA_TYPES:
                got[p[2]] = dshadow.classify(p[2], p[1], fin.get(p[2]) if p[1].isupper() else None, {})[0]
        check('classify: plain D_ -> ok-overridden', got.get('_D_00871234') == 'ok-overridden', got)
        check('classify: file-static D_ -> BUG private', got.get('_D_00871238', '').startswith('BUG private'), got)
        check('classify: function-local static + guard -> REVIEW static',
              any(k.startswith('__ZZ') and v.startswith('REVIEW static') for k, v in got.items()), got)
        check('classify: GCC vtable -> BUG gcc-vtable', got.get('__ZTV4Poly') == 'BUG gcc-vtable', got)
        check('classify: class-static D_ (_ZN1K10D_00871240E) -> BUG private', got.get('__ZN1K10D_00871240E', '').startswith('BUG private'), got)
        check('classify: placeholder class name CD_000D02D0 is not a D_ object',
              not any(k.startswith('__ZN11CD_000D02D0') and v.startswith('BUG') for k, v in got.items()), got)
        # the proposed gamelink rule, executed from the patched source text
        pt = os.path.join(PORT, 'tools', 'audit', 'patches', 'dshadow_rule.patch')
        wd = os.path.join(td, 'gl'); os.makedirs(os.path.join(wd, 'ports', 'dreamcast', 'tools'))
        shutil.copy(os.path.join(PORT, 'tools', 'gamelink.py'), os.path.join(wd, 'ports', 'dreamcast', 'tools', 'gamelink.py'))
        r = subprocess.run(['git', 'apply', pt], cwd=wd, capture_output=True, text=True)
        if r.returncode:   # already integrated by the lead (b5): the current file is the patched state
            rv = subprocess.run(['git', 'apply', '-R', '--check', pt], cwd=wd, capture_output=True, text=True)
            if rv.returncode == 0: print('     dshadow_rule.patch already applied in the current tools/gamelink.py'); r = rv
            else:   # integrated, and gamelink.py edited around it since (hunk context stale): decide from the content
                sys.path.insert(0, os.path.join(PORT, 'tests', 'audit')); import patchstate as PS
                inte, frac, det = PS.integrated(pt)
                if inte: print(f'     dshadow_rule.patch integrated in the current tools/gamelink.py ({det}); testing the current file'); r = subprocess.CompletedProcess([], 0)
        check('dshadow_rule.patch applies to (or is integrated in) the current tools/gamelink.py', r.returncode == 0, r.stderr)
        if r.returncode == 0:
            pg = open(os.path.join(wd, 'ports', 'dreamcast', 'tools', 'gamelink.py')).read()
            src = pg[pg.index('DSHADOW_D = '):pg.index('    return out\n', pg.index('def data_shadow')) + len('    return out\n')]
            ns = {'re': re, 'TEXT_END': G.TEXT_END,
                  'nm_all': lambda o: tuple((p[1] if len(p) == 3 else 'U', p[-1]) for p in (l.split() for l in
                            subprocess.run(['sh-elf-nm', o], capture_output=True, text=True).stdout.splitlines()) if len(p) in (2, 3))}
            exec(src, ns)
            fa = set(ns['data_shadow'](objs[0], {'gSomething': 0x00880000}))
            fb = ns['data_shadow'](objs[1], {})
            check('data_shadow(tu_a) = file-static D_, class-static D_, GCC vtable (not the plain D_, not CD_ / local statics)',
                  fa == {'D_00871238', '_ZN1K10D_00871240E', '_ZTV4Poly'}, fa)
            check('data_shadow(tu_b) = nothing (references only)', fb == [], fb)
            check('patched closure loop routes a flagged one-function unit to bin2asm',
                  "shadow = data_shadow(obj, names)" in pg and "(data shadow) [-> bin2asm fallback]" in pg and 'path, inst = gen_path(a), None' in pg)
        check('classify: named data at an original address -> BUG named',
              dshadow.classify('_gSomething', 'B', 0x8c020000, {'gSomething': 0x00880000})[0].startswith('BUG named'))
    finally:
        shutil.rmtree(td)
    print(f'dshadow_link: {len(FAILS)} failures')
    return 1 if FAILS else 0

if __name__ == '__main__':
    sys.exit(main())
