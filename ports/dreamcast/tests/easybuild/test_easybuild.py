#!/usr/bin/env python3
"""Easy builder host test (make th-easybuild, part of test-host). Seconds; no game data, no toolchain run.
1. Dry-runs easybuild.py (native, bundle and docker plans; GDI / CDI; release / --debug-tools) against a fake game folder
   and checks every make target and result path it uses exists in the current Makefile.
2. Checks easybuild/package.sh --list (the zip contents plan): the build's inputs are in the source snapshot, nothing
   proprietary or generated is (game data, build outputs, tools/local Metrowerks / wibo), and the host components exist.
3. Shell / python syntax of the bundle scripts (bash -n, py_compile)."""
import os, re, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
DC = os.path.dirname(os.path.dirname(HERE))
EB = os.path.join(DC, 'easybuild')
sys.path.insert(0, EB)
import easybuild  # noqa: E402

fails = []


def check(ok, msg):
    if not ok:
        fails.append(msg)


mk = open(os.path.join(DC, 'Makefile')).read()
targets = set(re.findall(r'^([A-Za-z0-9_./-]+)\s*:(?!=)', mk, re.M))

# ---- 1. plans
with tempfile.TemporaryDirectory() as t:
    game = os.path.join(t, 'game')
    for p in easybuild.NEED_GAME:
        f = os.path.join(game, *p)
        os.makedirs(os.path.dirname(f), exist_ok=True)
        if p[-1] in ('BIN', 'ADX'):
            os.makedirs(f, exist_ok=True)
        else:
            open(f, 'w').close()
    check(easybuild.find_game_root(game) == game, 'find_game_root on the fake game folder')
    out = os.path.join(t, 'out')
    for kind in ('gdi', 'cdi'):
        for dev in (False, True):
            steps, _ = easybuild.plan(kind, game, out, 'native', 2, None, dev)
            script = [s for s in steps if s[1][0] == 'bash'][0][1][2]
            goals = [w for w in script.split('make', 1)[1].split() if not w.startswith('-') and '=' not in w]
            for g in goals:
                check(g in targets, 'native %s dev=%s: make target %r not in the Makefile' % (kind, dev, g))
            for v in re.findall(r'(\w+)=\S*', script.split('make', 1)[1]):
                check(v in ('GAME',) or re.search(r'\b%s\b' % v, mk), 'make variable %s unknown to the Makefile' % v)
            cp = [s for s in steps if s[1][0] == '@copy'][0][1][1]
            rel = os.path.relpath(cp, easybuild.DC)
            check(rel in mk or rel + '/' in mk, 'result path %s not produced by the Makefile' % rel)
            if not os.path.exists(os.path.join(easybuild.REPO, 'orig', 'SLUS_218.46')):
                check(any(s[1][0] == '@origlink' for s in steps), 'native plan without orig/ link step')
            bsteps, _ = easybuild.plan(kind, game, out, 'bundle', 2, None, dev)
            a = bsteps[0][1]
            check(a[0].endswith('sonicdc-run.sh') and '--folder' in a and '--' + kind in a and ('--debug-tools' in a) == dev,
                  'bundle plan argv %s' % a)
    # CLI dry run end to end (native mode, nothing executed)
    r = subprocess.run([sys.executable, os.path.join(EB, 'easybuild.py'), '--folder', game, '--gdi', '--dry-run',
                        '--mode', 'native', '--work', os.path.join(t, 'w'), '--out', out], capture_output=True, text=True)
    check(r.returncode == 0 and 'PROF=0 dist' in r.stdout, 'easybuild.py --dry-run: rc %d %s' % (r.returncode, (r.stdout + r.stderr)[-300:]))

# ---- 2. package list
r = subprocess.run([os.path.join(EB, 'package.sh'), '--list'], capture_output=True, text=True)
if r.returncode and 'missing on this machine' in r.stderr:
    print('th-easybuild: package list SKIP (%s)' % r.stderr.strip().splitlines()[-1])
else:
    check(r.returncode == 0, 'package.sh --list rc %d: %s' % (r.returncode, r.stderr[-300:]))
    rows = [l.split('\t') for l in r.stdout.splitlines() if '\t' in l]
    dst = {b for a, b in rows}
    src = {b[len('/opt/sonicdc/src/'):] for b in dst if b.startswith('/opt/sonicdc/src/')}
    need = ['ports/dreamcast/Makefile', 'ports/dreamcast/env.sh', 'ports/dreamcast/easybuild/easybuild.py',
            'ports/dreamcast/easybuild/isoread.py', 'ports/dreamcast/easybuild/sonicdc-build', 'ports/dreamcast/src/game/mw_vtables.csv',
            'ports/dreamcast/tools/gamelink.py', 'ports/dreamcast/tools/mwabi.py', 'ports/dreamcast/assets/sfd_inventory.csv',
            'ports/dreamcast/tools/memguard.sh', 'config/symbols.txt', 'analysis/functions/inventory.tsv']
    for n in need:
        check(n in src, 'snapshot lacks %s' % n)
    check(any(s.startswith('src/') and s.endswith('.cpp') for s in src), 'snapshot lacks the decomp sources (src/)')
    check(any(s.startswith('include/') for s in src), 'snapshot lacks include/')
    for d in ('/opt/toolchains/kos', '/opt/toolchains/sh-elf', '/root/src/venv', '/root/src/pvrtex/pvrtex', '/root/src/ffmpeg/inst/bin',
              '/root/src/vgmstream/build/cli/vgmstream-cli', '/usr/local/bin/cdi4dc', '/usr/lib/llvm-19/lib/libclang-19.so',
              '/root/src/gmpdev/root/usr/include', '/usr/bin/make', '/usr/bin/genisoimage', '/usr/bin/cmake'):
        check(d in dst, 'rootfs plan lacks %s' % d)
    bad = re.compile(r'(^|/)tools/local(/|$)|mwcps2|(^|/)wibo$|/opt/sonicdc/src/orig(/|$)|/assets/(extracted|converted)(/|$)'
                     r'|/ports/dreamcast/build(-[^/]*)?/|\.(iso|afs|sfd|adx|aix|irx)$|(^|/)SLUS_', re.I)
    for a, b in rows:
        check(not bad.search(a) and not bad.search(b), 'forbidden in the package: %s -> %s' % (a, b))
    # the normal build must not need the Metrowerks compiler: no build-path tool calls it
    for f in ('tools/gamelink.py', 'tools/mwabi.py', 'tools/mips2c.py', 'tools/overlays.py', 'Makefile'):
        txt = open(os.path.join(DC, f)).read()
        check(not re.search(r"^[^#\n]*(mw_vtables\.py|['\"]wibo['\"])", txt, re.M), '%s calls the MW compiler (mw_vtables.py / wibo)' % f)

# ---- 3. syntax
for f in ('sonicdc-build', 'sonicdc-run.sh', 'bundle-linux.sh', 'package.sh', 'build-linux.sh'):
    r = subprocess.run(['bash', '-n', os.path.join(EB, f)], capture_output=True, text=True)
    check(r.returncode == 0, 'bash -n %s: %s' % (f, r.stderr.strip()))
for f in ('easybuild.py', 'isoread.py', 'rootfs.py'):
    r = subprocess.run([sys.executable, '-m', 'py_compile', os.path.join(EB, f)], capture_output=True, text=True)
    check(r.returncode == 0, 'py_compile %s: %s' % (f, r.stderr.strip()))
ps1 = open(os.path.join(EB, 'SonicDCBuilder.ps1')).read()
for w in ('Make GDI', 'Make CDI', 'Include developer debug tools (slower)', 'Done! Your disc is in', 'Open folder',
          'wsl.exe --install', '--import $Distro', 'sonicdc-build', '/mnt/'):
    check(w in ps1, 'SonicDCBuilder.ps1 lacks %r' % w)
check(ps1.count('{') == ps1.count('}') and ps1.count('(') == ps1.count(')'), 'SonicDCBuilder.ps1 unbalanced braces / parentheses')

for f in fails:
    print('th-easybuild: FAIL', f)
print('th-easybuild: %s' % ('OK' if not fails else '%d failure(s)' % len(fails)))
sys.exit(1 if fails else 0)
