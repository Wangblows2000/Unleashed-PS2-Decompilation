#!/usr/bin/env python3
"""Translate + compile single units the way gamelink does (docs/ABI_AUDIT.md section 18).
usage: . ./env.sh; ~/src/venv/bin/python tools/audit/xlunits.py [--mips2c FILE] OUTDIR UNIT...
UNIT: a hex address (bin2asm from SLUS_218.46, then mips2c) or a decomp asm source (mips2c directly).
--mips2c FILE: a mips2c.py used instead of tools/mips2c.py (a copy with a tools/audit/patches/ patch applied); it runs
as tools/mips2c.py, so its __file__-relative tables (config/symbols.txt, src/game/*.txt) are the real ones.
Compile: gamelink CXX + FLAGS + M2C_FLAGS, under tools/memguard.sh 600. One line per unit: `ok|XL|CC UNIT [message]`,
then `xlunits: N ok, M failed`. Exit status 0 when every unit translates and compiles."""
import os, sys, subprocess
HERE = os.path.dirname(os.path.abspath(__file__)); PORT = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(PORT))


def main():
    a = sys.argv[1:]
    m2c = None
    if a[:1] == ['--mips2c']: m2c = os.path.abspath(a[1]); a = a[2:]
    out, units = a[0], a[1:]
    os.makedirs(out, exist_ok=True)
    os.chdir(PORT)
    sys.path.insert(0, os.path.join(PORT, 'tools'))
    for k, v in (('MIPS2C_FUNCS', 'build/game/funcaddrs.txt'), ('MIPS2C_MASKS', 'build/game/argmask_eff.txt'),
                 ('MIPS2C_TRACE', '1'), ('MIPS2C_ARGSP', 'sel')): os.environ.setdefault(k, v)
    if m2c:
        import types
        M = types.ModuleType('mips2c'); M.__file__ = os.path.join(PORT, 'tools', 'mips2c.py'); sys.modules['mips2c'] = M
        exec(compile(open(m2c).read(), M.__file__, 'exec'), M.__dict__)
    import mips2c, bin2asm
    import gamelink as GL
    mips2c.pool_init()
    ok = 0
    for u in units:
        isaddr = not u.endswith(('.cpp', '.c', '.s'))
        nm = f'func_{int(u, 16):08X}' if isaddr else os.path.basename(u).rsplit('.', 1)[0]
        if isaddr:
            try: txt = bin2asm.asm_text(int(u, 16))
            except SystemExit as e: print(f'XL {u} bin2asm: {e}'); continue
            src = os.path.join(out, nm + '.asm.cpp'); open(src, 'w').write(txt)
        else: src = u if os.path.isabs(u) else os.path.join(REPO, u)
        c = os.path.join(out, nm + '.cpp'); o = os.path.join(out, nm + '.o')
        rc, msg = mips2c.pool_job(src, c)
        if rc: print(f'XL {u} {msg}'); continue
        r = subprocess.run(['tools/memguard.sh', '600', GL.CXX] + GL.FLAGS + list(getattr(GL, 'M2C_FLAGS', [])) + [c, '-o', o],
                           capture_output=True, text=True)
        if r.returncode: print(f'CC {u} {r.stderr.strip()[-300:]}'); continue
        print(f'ok {u}'); ok += 1
    print(f'xlunits: {ok} ok, {len(units) - ok} failed')
    sys.exit(0 if ok == len(units) else 1)


if __name__ == '__main__':
    main()
