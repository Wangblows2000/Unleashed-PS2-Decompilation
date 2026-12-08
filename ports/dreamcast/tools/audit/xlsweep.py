#!/usr/bin/env python3
"""Whole-binary translator coverage sweep (docs/ABI_AUDIT.md section 18).

Every inventory function of the main text [0x0D0000, 0x6FF1E4) (analysis/functions/inventory.tsv, SLUS_218.46) goes
through tools/bin2asm.py (asm_text) and tools/mips2c.py (translate_file), the path gamelink takes for a function it
translates from the binary; every decomp asm fallback (src/**: `extern "C" asm` functions) goes through mips2c directly.
Translation only (no compile). A failure is classified by its message: these are the classes a future link (gameplay
code, more of the binary) would hit, beyond the units the current closure pulls in.
usage: . ./env.sh; [XLSWEEP_MIPS2C=FILE] ~/src/venv/bin/python tools/audit/xlsweep.py [OUTDIR] [--jobs N (default 2)] [--limit N]
(XLSWEEP_MIPS2C: a mips2c.py to use instead of tools/mips2c.py, e.g. a copy with a tools/audit/patches/ patch applied)
Tables: MIPS2C_FUNCS / MIPS2C_MASKS from build/game (read only) like gamelink. -> OUTDIR/sweep.tsv (default build-abi/xlfail)"""
import os, re, sys, glob, collections, tempfile, traceback
from concurrent.futures import ProcessPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(PORT))
TEXT_LO, TEXT_END = 0x000D0000, 0x006FF1E4


def init():
    sys.path.insert(0, os.path.join(PORT, 'tools'))
    if os.environ.get('XLSWEEP_MIPS2C'):   # a patched mips2c.py to try: runs as tools/mips2c.py (its tables are __file__-relative)
        import types
        M = types.ModuleType('mips2c'); M.__file__ = os.path.join(PORT, 'tools', 'mips2c.py'); sys.modules['mips2c'] = M
        exec(compile(open(os.environ['XLSWEEP_MIPS2C']).read(), M.__file__, 'exec'), M.__dict__)
    os.environ.setdefault('MIPS2C_FUNCS', os.path.join(PORT, 'build', 'game', 'funcaddrs.txt'))
    os.environ.setdefault('MIPS2C_MASKS', os.path.join(PORT, 'build', 'game', 'argmask_eff.txt'))
    os.environ.setdefault('MIPS2C_TRACE', '1'); os.environ.setdefault('MIPS2C_ARGSP', 'sel')
    import mips2c
    mips2c.pool_init()


def msg_class(m):
    m = re.sub(r'\s+', ' ', m.strip())
    m = re.sub(r'[0-9A-Fa-f]{8}', 'X', m); m = re.sub(r'@\w+', '@L', m); m = re.sub(r'\bD_X\b', 'D_X', m)
    m = re.sub(r'(unsupported (?:mem|freg|branch target|\.word)) .*', r'\1 ...', m)
    return m[:90]


def one(job):
    kind, key = job
    import mips2c, bin2asm
    td = tempfile.mkdtemp(prefix='xlsw', dir=os.environ.get('XLSWEEP_TMP'))
    try:
        if kind == 'bin':
            try: txt = bin2asm.asm_text(key)
            except SystemExit as e: return kind, key, 'fail', 'bin2asm: ' + str(e)
            src = os.path.join(td, f'func_{key:08X}.cpp'); open(src, 'w').write(txt)
        else:
            src = key
        rc, msg = mips2c.pool_job(src, os.path.join(td, 'out.cpp'))
        return kind, key, ('ok' if rc == 0 else 'fail'), ('' if rc == 0 else msg)
    except Exception as e:
        return kind, key, 'fail', 'exception: ' + type(e).__name__ + ': ' + str(e)[:120]
    finally:
        for f in glob.glob(os.path.join(td, '*')): os.remove(f)
        os.rmdir(td)


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    jobs = int(sys.argv[sys.argv.index('--jobs') + 1]) if '--jobs' in sys.argv else 2
    lim = int(sys.argv[sys.argv.index('--limit') + 1]) if '--limit' in sys.argv else 0
    for k in ('--jobs', '--limit'):
        if k in sys.argv: args.remove(sys.argv[sys.argv.index(k) + 1])
    out = args[0] if args else os.path.join(PORT, 'build-abi', 'xlfail')
    os.makedirs(out, exist_ok=True)
    inv = []
    for l in open(os.path.join(REPO, 'analysis', 'functions', 'inventory.tsv')).read().splitlines()[1:]:
        c = l.split('\t')
        if c[0] == 'SLUS_218.46':
            a = int(c[1], 16)
            if TEXT_LO <= a < TEXT_END: inv.append(a)
    inv = sorted(set(inv))
    asm = []
    for f in sorted(glob.glob(os.path.join(REPO, 'src', '**', '*.cpp'), recursive=True)):
        try: t = open(f, errors='replace').read()
        except OSError: continue
        if 'extern "C" asm' in t: asm.append(f)
    js = [('bin', a) for a in inv] + [('asm', f) for f in asm]
    if lim: js = js[:lim // 2] + [j for j in js if j[0] == 'asm'][:lim // 2]
    res = []
    with ProcessPoolExecutor(jobs, initializer=init) as ex:
        for r in ex.map(one, js, chunksize=64): res.append(r)
    C = collections.Counter(); X = {}
    with open(os.path.join(out, 'sweep.tsv'), 'w') as f:
        f.write('kind\tunit\tstatus\tclass\tmessage\n')
        for kind, key, st, msg in res:
            u = f'{key:08X}' if kind == 'bin' else os.path.relpath(key, REPO)
            cl = msg_class(msg) if st == 'fail' else ''
            f.write(f'{kind}\t{u}\t{st}\t{cl}\t{msg[:200]}\n')
            C[(kind, st, cl)] += 1; X.setdefault((kind, st, cl), u)
    n = collections.Counter((k, s) for k, _, s, _ in res)
    print(f'xlsweep: {len(inv)} inventory functions (bin2asm + mips2c): {n[("bin", "ok")]} ok, {n[("bin", "fail")]} fail; '
          f'{len(asm)} decomp asm units (mips2c): {n[("asm", "ok")]} ok, {n[("asm", "fail")]} fail -> {os.path.join(out, "sweep.tsv")}')
    for (kind, st, cl), k in sorted(C.items(), key=lambda x: (x[0][0], -x[1])):
        if st == 'fail': print(f'  {kind:3s} {k:5d}  {cl}   e.g. {X[(kind, st, cl)]}')


if __name__ == '__main__':
    main()
