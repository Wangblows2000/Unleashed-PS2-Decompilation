#!/usr/bin/env python3
"""Re-translate the code-size sample (build-sh4/csz/list.txt, every 40th unit of build/game/mips2c) with a (patched)
mips2c in several build-variable variants, in one process per variant. Sources: build/game/bin2asm/asm/<unit> or the
decomp asm fallback of the same basename under ../../src.
usage: csz_m2c.py MIPS2C.py MASKS OUTDIR VARIANT=ENV[,ENV...] ...   e.g. base=MIPS2C_TRACE=1,MIPS2C_ARGSP=all"""
import os, sys, importlib.util
m2c, masks, out = sys.argv[1], sys.argv[2], sys.argv[3]
port = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
idx = {}
for root, _, fs in os.walk(os.path.join(port, '..', '..', 'src')):
    for f in fs: idx.setdefault(f, os.path.join(root, f))
units = [l.strip() for l in open(os.environ.get('CSZ_LIST') or os.path.join(port, 'build-sh4', 'csz', 'list.txt')) if l.strip()]   # CSZ_LIST: another unit list
def src(u):
    b = os.path.join(port, 'build', 'game', 'bin2asm', 'asm', u)
    return b if os.path.exists(b) else idx.get(u)
for v in sys.argv[4:]:
    name, envs = v.split('=', 1)
    pid = os.fork()
    if pid == 0:
        for e in envs.split(','): k, x = e.split('=', 1); os.environ[k] = x
        os.environ['MIPS2C_MASKS'] = masks; os.environ['MIPS2C_FUNCS'] = os.path.join(port, 'build', 'game', 'funcaddrs.txt')
        spec = importlib.util.spec_from_loader('mips2c', loader=None); mod = importlib.util.module_from_spec(spec)
        mod.__file__ = os.path.join(port, 'tools', 'mips2c.py'); sys.modules['mips2c'] = mod
        exec(compile(open(m2c).read(), mod.__file__, 'exec'), mod.__dict__)
        mod.load_tables(); d = os.path.join(out, name); os.makedirs(d, exist_ok=True); bad = 0
        for u in units:
            s = src(u)
            try: mod.translate_file(s, os.path.join(d, u))
            except BaseException as e: bad += 1; open(os.path.join(d, u), 'w').write(f'#error {type(e).__name__}\n')
        print(f'csz_m2c: {name}: {len(units)} units, {bad} failed'); sys.stdout.flush(); os._exit(0)
    os.waitpid(pid, 0)
