#!/usr/bin/env python3
"""Game-object cache tests (tools/gamelink.py compile_one / unit_key / UnitPool, Makefile game stamp).
Run: . ./env.sh && python3 tests/gamelink/test_unit_cache.py [GAMELINK_PY [MAKEFILE]]
A temp tree holds four units (one mips2c-translated asm unit, a plain decomp unit using the plugin's aggregate
return, a decomp unit that uses an xargs.h name, a decomp unit that does not compile), a copy of the plugin and of
the port include dir. Each step changes one input and checks EXACTLY which units the compiler ran for: inputs that
matter rebuild their units, inputs that do not (mtime-only touches, FPUDETECT, GAMELINK_JOBS) rebuild nothing.
Needs sh-elf-g++ and build/mwret.so (read only; copied)."""
import os, sys, shutil, tempfile, subprocess, importlib.util, threading, time
PORT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
if not os.path.isdir(os.path.join(PORT, 'tools')): PORT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
GL = sys.argv[1] if len(sys.argv) > 1 else os.path.join(PORT, 'tools', 'gamelink.py')
MK = sys.argv[2] if len(sys.argv) > 2 else os.path.join(PORT, 'Makefile')
REPO = os.path.dirname(os.path.dirname(PORT))
FAILS = []
def check(name, ok, detail=''):
    print(('ok   ' if ok else 'FAIL ') + name + (f'  ({detail})' if detail and not ok else ''))
    if not ok: FAILS.append(name)

# ---- temp tree shaped like the repo: T/{src,include,config} + T/ports/dreamcast/{tools,src/game,build} ----
# The gamelink.py under test is copied to T/ports/dreamcast/tools, so every path it derives lands in the temp tree.
# Inputs the steps edit (plugin, port include dir, decomp include/) are copies; the rest are links to the real files.
T = tempfile.mkdtemp(prefix='gl_cache_')
TP = os.path.join(T, 'ports', 'dreamcast'); TT = os.path.join(TP, 'tools')
os.makedirs(TT); os.makedirs(os.path.join(TP, 'src', 'game')); os.makedirs(os.path.join(TP, 'build', 'game'))
for f in os.listdir(os.path.join(PORT, 'tools')):
    if f.endswith('.py') and f != 'gamelink.py': os.symlink(os.path.join(PORT, 'tools', f), os.path.join(TT, f))
shutil.copy(GL, os.path.join(TT, 'gamelink.py'))
for f in os.listdir(os.path.join(PORT, 'src', 'game')):
    if f != 'include': os.symlink(os.path.join(PORT, 'src', 'game', f), os.path.join(TP, 'src', 'game', f))
os.symlink(os.path.join(PORT, 'src', 'mem'), os.path.join(TP, 'src', 'mem'))
shutil.copytree(os.path.join(PORT, 'src', 'game', 'include'), os.path.join(TP, 'src', 'game', 'include'))
shutil.copytree(os.path.join(REPO, 'include'), os.path.join(T, 'include'))
os.symlink(os.path.join(REPO, 'config'), os.path.join(T, 'config'))
for d in ('asm', 'gameplay'): os.makedirs(os.path.join(T, 'src', d))
PLUG = os.path.join(PORT, 'build', 'mwret.so')
if not shutil.which(os.environ.get('KOS_CCPLUS', 'sh-elf-g++')) or not os.path.exists(PLUG):
    print('skip: needs sh-elf-g++ (. ./env.sh) and build/mwret.so'); sys.exit(0)
shutil.copy(PLUG, os.path.join(TP, 'build', 'mwret.so'))
sys.path.insert(0, TT)
spec = importlib.util.spec_from_file_location('gamelink', os.path.join(TT, 'gamelink.py')); gl = importlib.util.module_from_spec(spec)
spec.loader.exec_module(gl)
gl.OCACHE = os.path.join(T, 'ocache')   # never the host store
assert gl.OUT.startswith(T) and gl.SRC.startswith(T) and gl.MWRET.startswith(T) and gl.XARGS_H.startswith(T)
PATCHED = hasattr(gl, 'UnitPool')
SRC, OUT = gl.SRC, gl.OUT
xname = gl.XARGS_NAMES[0]
U = {
    'm2c': (os.path.join(SRC, 'asm', 'asm_func_000D91A0.cpp'), open(os.path.join(REPO, 'src', 'asm', 'asm_func_000D91A0.cpp')).read()),
    'plain': (os.path.join(SRC, 'gameplay', 't_func_00100000.cpp'),
              '#include "common.h"\nstruct S3 { int a, b, c; };\n'
              'extern "C" S3 func_00100000(int x) { S3 s = { x, x + 1, x + 2 }; return s; }\n'),
    'xargs': (os.path.join(SRC, 'gameplay', 't_func_00100100.cpp'),
              f'#include "common.h"\nextern "C" int {xname}(int, int, int, int, int, int, int, int, int);\n'
              f'extern "C" int func_00100100(int a) {{ return {xname}(a, 0, 0, 0, 0, 0, 0, 0, 9); }}\n'),
    'bad': (os.path.join(SRC, 'gameplay', 't_func_00100200.cpp'),
            '#include "common.h"\nextern "C" int func_00100200(void) { return undeclared_x; }\n'),
}
for p, t in U.values(): open(p, 'w').write(t)
open(os.path.join(T, 'funcaddrs.txt'), 'w').write('000D91A0\n')
open(gl.ARGMASK_EFF, 'w').write('')
os.environ['MIPS2C_FUNCS'] = os.path.join(T, 'funcaddrs.txt'); os.environ['MIPS2C_MASKS'] = gl.ARGMASK_EFF
CC = os.path.basename(gl.CXX)
import mips2c   # translate in this process (the spawn pool would re-run this script); same translate_file
mips2c.pool_init(); mips2c.track_begin()
class Done:
    def __init__(self, v): self.v = v
    def result(self): return self.v
M2C = []
gl.m2c_job = lambda path, dst: (M2C.append(path), Done(mips2c.track_job(path, dst)))[1]
gl.in_worker = lambda fn, *a: fn(*a)   # the same functions, here

def reset_run_caches():   # a new gamelink process: per-run caches start empty
    gl._MT.clear(); gl._RW[0] = None; gl._CS.clear()
    if PATCHED: gl._KP.clear(); gl._PITEMS.clear()
    if hasattr(gl, '_NMV'): gl._NMV.clear()
COMPILES = []; CMDS = []; _run = subprocess.run
def _spy(cmd, *a, **k):   # compiler runs that produce an object (not `--version` probes)
    if cmd and cmd[0] == gl.CXX and '-c' in cmd: COMPILES.append(cmd[-1]); CMDS.append(cmd)
    return _run(cmd, *a, **k)
subprocess.run = _spy
def build(step):
    """compile_one for every unit (one gamelink run); returns the set of units the compiler ran for."""
    reset_run_caches(); ran = set(); res = {}
    for k, (p, _) in U.items():
        n0 = len(COMPILES); res[k] = gl.compile_one(p, None, None)
        if len(COMPILES) != n0: ran.add(k)
    return ran, res
def expect(step, got, want, base_want=None):
    w = want if PATCHED else (base_want if base_want is not None else want)
    check(f'{step}: compiled {sorted(w) or "nothing"}', got == w, f'got {sorted(got)}')
def bump(p, data=None):   # content change (data appended) or mtime-only touch; newer than every object so far
    time.sleep(0.02)
    if data is not None: open(p, 'ab').write(data)
    os.utime(p)
def snap(): return {k: open(r[0], 'rb').read() for k, r in RES.items() if r[0]}
ALL3 = {'m2c', 'plain', 'xargs'}; DEC = {'plain', 'xargs'}
BAD = {'bad'}   # the failing unit: base gamelink recompiles it on every run; patched only when its key changes
AM = gl.ARGMASK_EFF   # a mips2c-unit dependency (touch = mips2c re-translates, same output)

got, RES = build('S0'); expect('S0 first build', got, ALL3 | BAD)
check('S0 objects built, bad unit fails', all(RES[k][0] for k in ALL3) and RES['bad'][0] is None, str({k: v[1] for k, v in RES.items()}))
O0 = snap(); plug0 = open(gl.MWRET, 'rb').read(); xa0 = open(gl.XARGS_H, 'rb').read(); cw0 = open(gl.COMMON_WRAP, 'rb').read()
got, _ = build('S1'); expect('S1 no change', got, set(), BAD)
bump(gl.MWRET); bump(AM); got, _ = build('S2'); expect('S2 plugin + mips2c input touched, same bytes', got, set(), BAD)
os.environ['FPUDETECT'] = '1'; os.environ['GAMELINK_JOBS'] = '3'
got, _ = build('S3'); expect('S3 FPUDETECT / GAMELINK_JOBS set', got, set(), BAD)
del os.environ['FPUDETECT'], os.environ['GAMELINK_JOBS']
bump(gl.MWRET, b'\0' * 64); bump(AM); got, _ = build('S4'); expect('S4 plugin bytes changed: decomp units only', got, DEC | BAD)
# an xargs.h edit plus any other reason to re-check keys (here: plugin mtime; in practice a hw_rewrite edit)
bump(gl.XARGS_H, b'/* edit */\n'); bump(gl.MWRET)
got, _ = build('S5'); expect('S5 xargs.h changed: only the unit using it', got, {'xargs'}, DEC | BAD)
bump(gl.COMMON_WRAP, b'/* edit */\n'); bump(AM); got, _ = build('S6'); expect('S6 common.h changed: decomp units only', got, DEC | BAD)
for p, d in ((gl.MWRET, plug0), (gl.XARGS_H, xa0), (gl.COMMON_WRAP, cw0)): time.sleep(0.02); open(p, 'wb').write(d)
h0 = gl.STAT['cache: object store hit'][0]
got, RES = build('S7'); expect('S7 plugin + headers reverted: no compile (object store)', got, BAD, DEC | BAD)
if PATCHED:
    check('S7 two object store hits', gl.STAT['cache: object store hit'][0] - h0 == 2, gl.STAT['cache: object store hit'][0] - h0)
    check('S7 restored objects byte-identical to the first build', snap() == O0)
gl.DECOMP_FLAGS = gl.DECOMP_FLAGS + ['-fno-common']
got, _ = build('S8'); expect('S8 decomp-only flag added: decomp units only', got, DEC | BAD)
gl.DECOMP_FLAGS = gl.DECOMP_FLAGS[:-1]
got, _ = build('S9'); expect('S9 flag removed again: no compile (object store)', got, BAD, DEC | BAD)
gl.FLAGS = ['-O2' if f == '-Os' else f for f in gl.FLAGS]
got, R10 = build('S10'); expect('S10 -Os -> -O2: every unit (mips2c units too)', got, ALL3 | BAD)
O10 = {k: open(r[0], 'rb').read() for k, r in R10.items() if r[0]}   # the -O2 objects (hot_o2 steps below)
gl.FLAGS = ['-Os' if f == '-O2' else f for f in gl.FLAGS]
got, RES = build('S11'); expect('S11 -Os again: no compile (object store)', got, BAD, ALL3 | BAD)
if PATCHED: check('S11 objects equal the first build', snap() == O0)
# translations are kept by the table rows the unit read (m2cdep.pickle): row() = a new link's argmask_eff.txt
def row(t):
    time.sleep(0.02); open(AM, 'w').write(t); mips2c.pool_init(); mips2c.track_begin()
    gl._M2CDEP = None; gl.m2c_deps_load(); del M2C[:]
os.environ['MIPS2C_MAYDEF'] = os.path.join(T, 'maydef.txt'); open(os.environ['MIPS2C_MAYDEF'], 'w').close()
row(''); got, _ = build('T0'); gl.m2c_deps_save(); check('T0 no records yet: translated', len(M2C) == 1, M2C)
rec = gl._M2CDEP[1]; reads = list(rec.values())[0][3].split('\n'); check('T0 the unit\'s own row is among its records', 'MASKS func_000D91A0' in reads, reads[:20])
row('func_00123450 1 0 0 -\n'); got, _ = build('T1'); expect('T1 another function\'s row', got, set(), BAD); check('T1 not translated', not M2C, M2C)
gl.m2c_deps_save(); row('func_000D91A0 1 0 0 -\n'); got, _ = build('T2'); check('T2 its own row changed: translated', len(M2C) == 1, M2C)
expect('T2 and compiled', got, {'m2c'}, BAD); gl.m2c_deps_save()
row('func_000D91A0 1 0 0 -\n'); bump(U['m2c'][0]); build('T3'); check('T3 source touched, same bytes: not translated', not M2C, M2C)
bump(U['m2c'][0], b'\n'); build('T4'); check('T4 source changed: translated', len(M2C) == 1, M2C); gl.m2c_deps_save()
gen = os.path.join(OUT, 'mips2c', os.path.basename(U['m2c'][0])); row('func_000D91A0 1 0 0 -\n'); bump(gen, b'/* x */\n'); build('T5')
check('T5 output changed by another hand: translated', len(M2C) == 1, M2C)
open(U['m2c'][0], 'w').write(U['m2c'][1]); row(''); got, RES = build('T6'); gl._M2CDEP = None
if PATCHED: check('T6 first tables again: objects equal the first build', snap() == O0)
# blocks.txt: a changed line concerns the units whose text spells its name (blkwords.pickle); the file as a whole only where no record is
BL = gl.BLOCKS; gl.BLOCKS = os.path.join(T, 'blocks.txt'); open(gl.BLOCKS, 'w').write('_func_00100000 3 1 1\n')
def blocks(t):
    time.sleep(0.02); open(gl.BLOCKS, 'w').write(t); gl._BLK.clear(); gl._BLKC[0] = None; gl.blk_lines.cache_clear()
CHK = []; ui = gl.unit_input
def _ui(path, *a): CHK.append(path); return ui(path, *a)
gl.unit_input = _ui; asked = lambda: {k for k, (p, _) in U.items() if p in CHK} - BAD
blocks('_func_00100000 3 1 1\n'); build('B0'); gl.nm_save(); gl._BLKW = None
blocks('_func_00100000 3 1 1\n_func_00999990 3 1 1\n'); CHK.clear(); got, _ = build('B1'); expect('B1 a line no unit spells', got, set(), BAD)
check('B1 and no unit read', not asked(), asked())
blocks('_func_00100000 3 1 3\n_func_00999990 3 1 1\n'); CHK.clear(); build('B2'); check('B2 the line of one unit changed: only that one read', asked() == {'plain'}, asked())
blocks('_func_00100000 3 1 3\n_func_000D91A0 3 1 1\n'); CHK.clear(); build('B3'); check('B3 a new line for the translated unit: only that one read', asked() == {'m2c'}, asked())
CHK.clear(); build('B4'); check('B4 nothing changed: nothing read', not asked(), asked())
gl._BLKW = {}; blocks('_func_00100000 3 1 1\n'); CHK.clear(); build('B5'); check('B5 no records: all read', asked() == ALL3, asked())
gl.BLOCKS = BL; gl._BLK.clear(); gl.blk_lines.cache_clear(); gl._BLKC[0] = None; gl._BLKW = {}; gl.unit_input = ui; gl._CS.clear(); build('B6')
# mips2c prelude edits: only units whose body uses the edited items re-key
P0 = mips2c.PRELUDE
mips2c.PRELUDE = P0 + 'static inline u32 dc_test_unused(u32 x) { return x + 1; }\n'; bump(AM)
got, _ = build('S13'); expect('S13 prelude helper added that the unit does not use: no compile', got, set(), {'m2c'} | BAD)
E0 = 'extern "C" void *mips_resolve_w(u32 addr, u32 hi_a1, u32 hi_a2, u32 hi_a3);'   # the unit's jr t9 uses it
assert E0 in P0
mips2c.PRELUDE = P0.replace(E0, 'extern "C" void *mips_resolve_w(u32 a, u32 h1, u32 h2, u32 h3);'); bump(AM)
got, _ = build('S14'); expect('S14 prelude declaration the unit uses edited: recompiled', got, {'m2c'}, {'m2c'} | BAD)
mips2c.PRELUDE = P0; bump(AM)
got, RES = build('S15'); expect('S15 prelude restored: no compile (object store)', got, set(), {'m2c'} | BAD)
if PATCHED: check('S15 objects equal the first build', snap() == O0)

if PATCHED:
    # absolute-path keys (before tree-relative keys) are accepted once and rewritten: applying the patch rebuilds nothing
    orig_key = gl.unit_key; seen = {}
    def spy(cmd, text, root=''):
        if not root: seen[cmd[-1]] = (cmd, text)
        return orig_key(cmd, text, root)
    gl.unit_key = spy; bump(gl.MWRET); bump(AM); build('probe'); gl.unit_key = orig_key
    seen = {o: v for o, v in seen.items() if not o.endswith('t_func_00100200.cpp.o')}
    reset_run_caches()
    check('S12 keys hold no tree path', all(T not in '\0'.join(v[0]) or orig_key(*v) != orig_key(*v, gl.REPO) for v in seen.values()))
    for o, (cmd, text) in seen.items(): open(o + '.key', 'w').write(gl.unit_key(cmd, text, gl.REPO))
    m0 = gl.STAT['cache: absolute-path key migrated'][0]
    bump(gl.MWRET); bump(AM); got, _ = build('S12'); expect('S12 absolute-path keys: no rebuild', got, set())
    check('S12 three absolute-path keys migrated', gl.STAT['cache: absolute-path key migrated'][0] - m0 == 3, gl.STAT['cache: absolute-path key migrated'][0] - m0)
    reset_run_caches()
    check('S12 keys rewritten tree-relative', all(open(o + '.key').read() == gl.unit_key(*v) for o, v in seen.items()))
    # nm cache carried over the re-date of an unchanged object (content key unchanged): no sh-elf-nm rerun
    o = RES['m2c'][0]; gl._NMV.clear(); gl.nm_all(o); NMS = []
    def nmspy(cmd, *a, **k):
        if cmd and cmd[0] == 'sh-elf-nm': NMS.append(cmd)
        return _spy(cmd, *a, **k)
    subprocess.run = nmspy; bump(AM); got, _ = build('S16'); gl._NMV.clear(); gl.nm_all(o); subprocess.run = _spy
    st = os.stat(o)
    check('S16 m2c unit re-dated, nm cache entry carried (no nm run)', got == set() and not [c for c in NMS if c[-1] == o]
          and gl._NMC[o][0] == (st.st_mtime_ns, st.st_size), len(NMS))
    # object store LRU cap
    gl.OCACHE_MB = 1; n_before = sum(len(f) for _, _, f in os.walk(gl.OCACHE))
    big = os.path.join(gl.OCACHE, 'ff', 'f' * 40 + '.o'); os.makedirs(os.path.dirname(big), exist_ok=True)
    open(big, 'wb').write(b'\0' * (2 << 20)); os.utime(big, (1, 1)); gl.stat_add('object store: stored')
    gl.ocache_prune()
    check('object store pruned to its cap, oldest first', not os.path.exists(big) and sum(len(f) for _, _, f in os.walk(gl.OCACHE)) == n_before)
    gl.OCACHE_MB = 1024
    # UnitPool: every job once, urgent requests jump the queue, close() cancels what nobody asked for
    order = []; lk = threading.Lock()
    def job(i):
        with lk: order.append(i)
        time.sleep(0.02); return i * i
    pool = gl.UnitPool(2)
    fs = [pool.submit(i, job, (i,), urgent=False) for i in range(30)]
    time.sleep(0.005); f29 = pool.submit(29, job, (29,))
    check('UnitPool: a second submit returns the same future', f29 is fs[29])
    check('UnitPool: result', f29.result() == 841)
    check('UnitPool: urgent unit ran before the queued ones ahead of it', order.index(29) < 5, order[:8])
    fs[10].result(); pool.close()
    check('UnitPool: no job ran twice', len(order) == len(set(order)))
    check('UnitPool: close() cancelled the queued jobs, all futures done', any(f.cancelled() for f in fs) and all(f.done() for f in fs))
if hasattr(gl, 'nm_forget'):
    # per-run symbol memo: one stat per object per run; a rewrite + nm_forget is seen at once
    o = RES['m2c'][0]; gl._NMV.clear(); n_stat = [0]; _st = os.stat
    def cstat(p, *a, **k):
        if p == o: n_stat[0] += 1
        return _st(p, *a, **k)
    os.stat = cstat
    s1 = gl.nm_all(o); k1 = n_stat[0]; s2 = gl.nm_all(o); gl.tsyms(o); gl.lsyms(o); gl.nm(o, '-u')
    check('nm memo: later reads in the run do not stat the object', k1 == 1 and n_stat[0] == 1 and s2 == s1, n_stat[0])
    t = next(n for ty, n in s1 if ty == 'T')
    _run(['sh-elf-objcopy', f'--weaken-symbol={t}', o], check=True); gl.nm_forget(o)
    s3 = gl.nm_all(o); os.stat = _st
    check('nm memo: nm_forget after objcopy returns the new symbols', ('W', t) in s3 and ('T', t) not in s3, [x for x in s3 if x[1] == t])
    gl._NMV.clear()

if PATCHED:
    # a copy of the tree at another path (deck.sh DECK_TREE seed, a worktree): no compile, same keys
    gl.nm_save(); O1 = {k: open(r[0], 'rb').read() for k, r in RES.items() if r[0]}   # as the walk left them
    T2 = T + '_moved'; shutil.copytree(T, T2, symlinks=True)
    spec2 = importlib.util.spec_from_file_location('gamelink2', os.path.join(T2, 'ports', 'dreamcast', 'tools', 'gamelink.py'))
    gl2 = importlib.util.module_from_spec(spec2); spec2.loader.exec_module(gl2); gl2.OCACHE = os.path.join(T2, 'ocache')
    gl2.m2c_job = gl.m2c_job; gl2.in_worker = gl.in_worker; gl2.DECOMP_FLAGS = gl.DECOMP_FLAGS; gl2.FLAGS = [f.replace(T, T2) for f in gl.FLAGS]
    U2 = {k: (p.replace(T, T2), t) for k, (p, t) in U.items()}
    for p, _ in U2.values(): os.utime(p)   # a checkout / sync: new mtimes, same bytes
    n0 = len(COMPILES); res2 = {k: gl2.compile_one(p, None, None) for k, (p, _) in U2.items() if k != 'bad'}
    check('S17 tree copied to another path, sources re-dated: no compile', len(COMPILES) == n0, COMPILES[n0:])
    check('S17 objects of the copy unchanged', all(open(res2[k][0], 'rb').read() == O1[k] for k in res2))
    shutil.rmtree(T2, ignore_errors=True)

# ---- resident hot set at -O2 (hot_o2, docs/MEMORY_FIT.md 19.23): only the unit at a hot address, back to -Os on leaving ----
if hasattr(gl, 'hot_o2'):
    A = 0x00123450; pp = U['plain'][0]
    def one(addr):
        reset_run_caches(); n0 = len(COMPILES); r = gl.compile_one(pp, None, addr); return r, COMPILES[n0:], CMDS[n0:]
    os0 = open(RES['plain'][0], 'rb').read() if RES['plain'][0] else None
    gl._HOT_O2 = {A}
    r, ran, cm = one(A)
    check('O2: hot unit at -O2 (compiled once, or the S10 -O2 object from the store), marked', r[0] and os.path.exists(r[0] + '.o2') and
          (len(ran) == 1 and '-O2' in cm[0] and '-Os' not in cm[0] or not ran and open(r[0], 'rb').read() == O10.get('plain')), f'{ran} {cm[0][:4] if cm else ""}')
    r, ran, _ = one(A); check('O2: next run up to date', r[0] and not ran, str(ran))
    r, ran, _ = one(None); check('O2: same unit, no address (not hot) compiled back at -Os', r[0] and not os.path.exists(r[0] + '.o2') and open(r[0], 'rb').read() == os0,
                                 f'{ran}')
    gl._HOT_O2 = set(); r, ran, _ = one(A)
    check('O2: address left the hot set: -Os object, no compile', r[0] and not ran and not os.path.exists(r[0] + '.o2') and open(r[0], 'rb').read() == os0, str(ran))
    gl._HOT_O2 = None

# ---- Makefile: which variables re-run gamelink (make -q on a stub tree) ----
M = os.path.join(T, 'mk', 'ports', 'dreamcast'); os.makedirs(M); os.makedirs(os.path.join(T, 'mk', 'orig'))
open(os.path.join(T, 'mk', 'orig', 'SLUS_218.46'), 'w').write(''); os.utime(os.path.join(T, 'mk', 'orig', 'SLUS_218.46'), (9e8, 9e8))
shutil.copy(MK, os.path.join(M, 'Makefile'))
deps = ['build/mwret.so', 'build/blkpack.so', 'build/psdata.bin', 'src/mem/blocks.txt'] + [f'tools/{x}.py' for x in ('gamelink', 'passthru_scan', 'mips2c', 'argmask', 'bin2asm', 'mwabi')] + \
       [f'src/game/{x}' for x in ('sdk_map.txt', 'mw_vtables.csv', 'force_bin.txt', 'wide_indirect.txt', 'hot_indirect.txt', 'overlay_roots.txt', 'unit_order.txt')] + \
       ['src/mem/hot.txt', 'src/mem/demote.txt']
for d in deps:
    os.makedirs(os.path.dirname(os.path.join(M, d)), exist_ok=True); open(os.path.join(M, d), 'w').write('')
    os.utime(os.path.join(M, d), (1e9, 1e9))
os.makedirs(os.path.join(M, 'tools', 'gccplugin'))
for f in ('gccplugin/mwret.cc', 'gccplugin/blkpack.cc', 'make_psdata.py'):
    open(os.path.join(M, 'tools', f), 'w').write(''); os.utime(os.path.join(M, 'tools', f), (9e8, 9e8))
os.utime(os.path.join(M, 'Makefile'), (1e9, 1e9))
def mq(*a):
    env = {k: v for k, v in os.environ.items() if k not in ('DIAG', 'WATCH', 'SQCHECK', 'FPUDETECT', 'ASM_C', 'GAME_ROOTS', 'TRACE', 'ARGSP', 'MAKEFLAGS', 'MAKELEVEL')}
    return subprocess.run(['make', '-q', '-C', M, 'build/game/objs.list'] + list(a), capture_output=True, text=True, env=env).returncode
def fresh():   # stamps for the default variables, objs.list newer than everything
    mq(); os.makedirs(os.path.join(M, 'build', 'game'), exist_ok=True)
    p = os.path.join(M, 'build', 'game', 'objs.list'); time.sleep(0.05); open(p, 'w').write(''); time.sleep(0.05)
fresh(); check('make: objs.list up to date', mq() == 0)
for var, want_patched, want_base in (('FPUDETECT=1', 0, 1), ('DIAG=1', 0, 1), ('WATCH=0x8C000000', 0, 1), ('SQCHECK=1', 0, 1),
                                     ('ASM_C=1', 0, 1), ('TRACE=1', 1, 1), ('ARGSP=all', 0, 1), ('GAME_ROOTS=func_004DEE60', 1, 0)):   # ASM_C / ARGSP: gone; TRACE ?= 0
    fresh(); r = mq(var); w = want_patched if 'game.stamp' in open(MK).read() else want_base
    check(f'make: {var} {"re-runs" if w else "does not re-run"} gamelink', r == w, f'make -q = {r}')
fresh(); os.utime(os.path.join(M, 'Makefile'))
w = 0 if 'game.stamp' in open(MK).read() else 1
check(f'make: Makefile edit {"re-runs" if w else "does not re-run"} gamelink', mq() == w)
if hasattr(gl, 'hot_o2'):   # the -O2 set is read by gamelink
    fresh(); os.utime(os.path.join(M, 'src', 'mem', 'hot.txt')); check('make: src/mem/hot.txt edit re-runs gamelink', mq() == 1)

shutil.rmtree(T, ignore_errors=True)
print(f'{"PASS" if not FAILS else "FAIL"}: {len(FAILS)} failures ({"patched" if PATCHED else "base"} gamelink {GL})')
sys.exit(1 if FAILS else 0)
