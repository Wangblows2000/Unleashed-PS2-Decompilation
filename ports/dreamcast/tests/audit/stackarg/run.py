#!/usr/bin/env python3
"""Stack-argument test (docs/ABI_AUDIT.md section 15): the audit plugin, the binary scanner and the mwret stack-arg pass
(tools/audit/patches/mwret_stackarg.patch) on fixtures compiled exactly like decomp units.
usage, from ports/dreamcast after `. ./env.sh`:  python3 tests/audit/stackarg/run.py [--run]
  1 audit plugin (tools/audit/stackarg.cc): emulated incoming stack bytes == crtl->args.size for every fixture
    definition; per-site stack bytes and call kinds (short declaration 0, full 8, variadic 12, function pointer,
    mwabi vtable slot).
  2 binary scanner (tools/audit/stackarg_scan.py): with the pass off (no-stackarg) the fixtures store into their incoming
    slots (6 by-value classes + the func_004FDCE0 coalescing pattern of tests/vmu/stackarg); with the patched plugin
    none does; the pass reports exactly the expected parameters; a sibcall forwarder that re-stores its incoming words
    (fx_sib.c, kos-cc -O2 like platform code) is classified P (pass-through, memory unchanged), a changed word W.
  3 --run (flycast-headless): sa_main.c calls every fixture with full arguments (same results both builds) and from a
    caller that reserves no outgoing area (canary words at the callee's entry sp): corrupted with the pass off,
    intact with the pass.
Output: build-abi/stackarg/test/. Exit status 0 = all checks pass."""
import os, re, sys, subprocess, shutil
PORT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
os.chdir(PORT)
T = 'tests/audit/stackarg'; O = 'build-abi/stackarg/test'; os.makedirs(O, exist_ok=True)
MG = ['tools/memguard.sh', '1000']
FAILS = []
def check(name, ok, detail=''):
    print(('ok   ' if ok else 'FAIL ') + name + (f'  ({detail})' if detail and not ok else ''))
    if not ok: FAILS.append(name)
def sh(cmd, **kw): return subprocess.run(MG + cmd, capture_output=True, text=True, **kw)

# plugins: the audit plugin and mwret.cc with the stack-arg pass (the patch applied, or the current file when the lead has
# integrated it: decided from the code content). Baseline = the same plugin with -fplugin-arg-mwret-no-stackarg.
D = subprocess.run(['sh-elf-g++', '-print-file-name=plugin'], capture_output=True, text=True).stdout.strip() + '/include'
GMP = []
g = os.path.expanduser('~/src/gmpdev/root/usr/include')
if os.path.isdir(g): GMP = ['-I' + g + '/x86_64-linux-gnu', '-I' + g]
def plugin(src, out):
    if os.path.exists(out) and os.path.getmtime(out) >= os.path.getmtime(src): return True
    r = sh(['g++', '-shared', '-fPIC', '-fno-rtti', '-O1', '-I' + D] + GMP + ['-o', out, src])
    if r.returncode: print(r.stderr[-2000:])
    return r.returncode == 0
pt = os.path.join(O, 'pt'); shutil.rmtree(pt, ignore_errors=True); os.makedirs(pt + '/tools/gccplugin')
shutil.copy('tools/gccplugin/mwret.cc', pt + '/tools/gccplugin/mwret.cc')
sys.path.insert(0, 'tests/audit'); import patchstate as PS
inte, frac, det = PS.integrated('tools/audit/patches/mwret_stackarg.patch')
if inte: ok, msg = True, ''; print(f'     mwret_stackarg.patch is integrated ({det}); testing the current mwret.cc')
else:
    r = subprocess.run(['patch', '-p3', '-s', '-i', os.path.abspath('tools/audit/patches/mwret_stackarg.patch')], cwd=pt, capture_output=True, text=True)
    ok, msg = r.returncode == 0, r.stdout + r.stderr + f' [content: {det}]'
check('mwret_stackarg.patch applies to (or is integrated in) tools/gccplugin/mwret.cc', ok, msg)
AUD = os.path.join(O, 'stackarg.so'); FIX = os.path.join(O, 'mwret.so')   # named mwret.so: plugin args are -fplugin-arg-mwret-*
check('audit plugin builds', plugin('tools/audit/stackarg.cc', AUD))
check('patched mwret builds', plugin(pt + '/tools/gccplugin/mwret.cc', FIX))
BASE = 'build/mwret.so'
FL = ['-Os', '-fno-optimize-sibling-calls', '-fno-exceptions', '-fno-rtti', '-fno-strict-aliasing', '-w',
      '-fpcc-struct-return', '-fsanitize=unreachable', '-fsanitize-trap=unreachable', '-fno-weak']   # gamelink FLAGS + decomp ABI

# 1 audit plugin
rec = {}
for f in ('fx_callee', 'fx_caller'):
    out = os.path.join(O, f + '.audit')
    r = sh(['kos-c++', '-S'] + FL + ['-fplugin=' + BASE, f'{T}/{f}.cpp', '-o', '/dev/null', '-fplugin=' + AUD, '-fplugin-arg-stackarg-out=' + out])
    check(f'audit compile {f}', r.returncode == 0, r.stderr[-500:])
    rec[f] = [l.rstrip('\n').split('\t') for l in open(out)] if os.path.exists(out) else []
Dd = {x[1]: int(x[2]) for v in rec.values() for x in v if x[0] == 'D'}
Rr = {x[1]: int(x[2]) for v in rec.values() for x in v if x[0] == 'R'}
check('audit: emulated stack bytes == crtl->args.size (all fixture definitions)', Dd and Dd == Rr, str(sorted(set(Dd.items()) ^ set(Rr.items()))))
want = {'fx_addr5': 4, 'fx_pair': 8, 'fx_f9': 4, 'fx_agg': 8, 'fx_ret': 4, '_ZN1C1mEiiii': 4, 'fx_coal': 16, 'fx_read': 8, 'fx_va': 0}
check('audit: incoming stack bytes per class (int 5, pair, float 9, aggregate, hidden return, this)',
      all(Dd.get(k) == v for k, v in want.items()), str({k: Dd.get(k) for k in want}))
C = {x[1]: (x[2], int(x[3]), x[4]) for x in rec['fx_caller'] if x[0] == 'C'}
check('audit: site bytes (short decl 0, full 8, variadic 12, fnptr 12, vtable slot 4)',
      C == {'cl_short': ('fx_addr5', 0, 'd'), 'cl_full': ('fx_read', 8, 'd'), 'cl_va': ('fx_va', 12, 'd'),
            'cl_fp': ('*', 12, 'fp'), 'cl_vt': ('*', 4, 'vt:V:20')}, str(C))

# 2 scanner, plain vs patched
def scan(o):
    rows = subprocess.run(['python3', 'tools/audit/stackarg_scan.py', o], capture_output=True, text=True).stdout.splitlines()
    return {p[0]: [a for a in p[5].split(',') if a.startswith('W:')] for p in (l.split('\t') for l in rows) if len(p) > 5}
stats = {}
for v in ('plain', 'fix'):
    for f in ('fx_callee', 'fdce0'):
        src = f'{T}/{f}.cpp' if f != 'fdce0' else 'tests/vmu/stackarg/fx_func_004FDCE0.cpp'
        o = os.path.join(O, f'{f}_{v}.o')
        r = sh(['kos-c++', '-c'] + FL + ['-fplugin=' + FIX] + (['-fplugin-arg-mwret-stackarg-stats'] if v == 'fix' else
               ['-fplugin-arg-mwret-no-stackarg']) + [src, '-o', o])
        check(f'compile {f} {v}', r.returncode == 0, r.stderr[-500:])
        if v == 'fix': stats[f] = sorted(l.split()[1:] for l in r.stderr.splitlines() if l.startswith('mwret-stackarg:'))
w_plain = {**scan(os.path.join(O, 'fx_callee_plain.o')), **scan(os.path.join(O, 'fdce0_plain.o'))}
w_fix = {**scan(os.path.join(O, 'fx_callee_fix.o')), **scan(os.path.join(O, 'fdce0_fix.o'))}
writers = {'fx_addr5', 'fx_pair', 'fx_f9', 'fx_agg', 'fx_ret', '_ZN1C1mEiiii', 'func_004FDCE0'}
check('scanner: unpatched fixtures store into their incoming slots', {k for k, v in w_plain.items() if v} >= writers,
      str({k: v for k, v in w_plain.items() if v}))
check('scanner: with the stack-arg pass no fixture stores into an incoming slot', not any(w_fix.values()),
      str({k: v for k, v in w_fix.items() if v}))
check('pass rewrites exactly the stack-passed by-value parameters', stats.get('fx_callee') == sorted(
      [['fx_addr5', 'e'], ['fx_pair', 'x'], ['fx_f9', 'i'], ['fx_agg', 'p'], ['fx_ret', 'd'], ['_ZN1C1mEiiii', 'e'],
       ['fx_coal', 't0'], ['fx_coal', 't1'], ['fx_coal', 't2'], ['fx_coal', 't3'], ['fx_read', 'e'], ['fx_read', 'f']]),
      str(stats.get('fx_callee')))
# pass-through stores (platform -O2 sibcalls, the ADX/AIX __wrap_ forwarders): the same word back = P, a new word = W
o = os.path.join(O, 'fx_sib.o')
r = sh(['kos-cc', '-O2', '-c', f'{T}/fx_sib.c', '-o', o])
check('compile fx_sib (kos-cc -O2)', r.returncode == 0, r.stderr[-500:])
rows = {p[0]: p[5].split(',') for p in (l.split('\t') for l in subprocess.run(['python3', 'tools/audit/stackarg_scan.py', o],
        capture_output=True, text=True).stdout.splitlines()) if len(p) > 5}
kinds = {n: sorted({(a.split(':')[0], a.split(':')[1]) for a in v if a[:1] in 'WP'}) for n, v in rows.items()}
check('scanner: a sibcall re-storing its incoming words is P (pass-through), a changed word is W',
      kinds.get('fx_sib_pass') == [('P', '0'), ('P', '12'), ('P', '4'), ('P', '8')]
      and kinds.get('fx_sib_mod') == [('P', '12'), ('P', '4'), ('P', '8'), ('W', '0')], str(kinds))
sz = lambda o: int(subprocess.run(['sh-elf-size', o], capture_output=True, text=True).stdout.splitlines()[1].split()[0])
print(f'info text bytes: fx_callee {sz(os.path.join(O, "fx_callee_plain.o"))} -> {sz(os.path.join(O, "fx_callee_fix.o"))}, '
      f'func_004FDCE0 {sz(os.path.join(O, "fdce0_plain.o"))} -> {sz(os.path.join(O, "fdce0_fix.o"))}')

# 3 runtime
if '--run' in sys.argv:
    F = os.environ.get('FLYCAST', os.path.expanduser('~/Downloads/saturncast-linux-x64/flycast'))
    res = {}
    for v in ('plain', 'fix'):
        elf = os.path.join(O, f'sa_{v}.elf'); run = os.path.join(O, f'run_{v}'); os.makedirs(run + '/system', exist_ok=True)
        r = sh(['kos-cc'] + os.environ.get('KOS_CFLAGS', '').split() + ['-O2', '-o', elf, f'{T}/sa_main.c', os.path.join(O, f'fx_callee_{v}.o')])
        check(f'link sa_{v}.elf', r.returncode == 0, r.stderr[-800:])
        if os.path.exists(run + '/serial.txt'): os.remove(run + '/serial.txt')
        # own CWD + absolute paths: concurrent emulators in one CWD could share one guest RAM (tools/run_flycast.sh)
        A = os.path.abspath
        subprocess.run([A(MG[0])] + MG[1:] + [F + '/flycast-headless', '--core', F + '/flycast_libretro.so', '--content', A(elf),
                        '--out', A(run), '--system', A(run + '/system'), '--fields', '120', '--wall-limit', '30',
                        '--opt', 'reicast_hle_bios=enabled', '--opt', 'reicast_threaded_rendering=disabled',
                        '--opt', 'reicast_emulate_framebuffer=enabled'],
                       env=dict(os.environ, FLYCAST_SERIAL_CONSOLE='1'), capture_output=True, cwd=A(run))
        s = open(run + '/serial.txt', errors='replace').read() if os.path.exists(run + '/serial.txt') else ''
        res[v] = s
        check(f'{v}: SATEST DONE 0 failures', 'SATEST DONE 0 failures' in s, ' '.join(l for l in s.splitlines() if 'FAIL' in l or 'DONE' in l)[-400:])
    pr = {v: {m.group(1): (int(m.group(2)), int(m.group(3))) for m in re.finditer(r'SAPROBE (\S+)\s+changed (\d+) result (-?\d+)', s)}
          for v, s in res.items()}
    print('info probes plain', pr.get('plain')); print('info probes fix  ', pr.get('fix'))
    check('plain: a register-only caller loses frame words (the bug reproduces)', any(c for c, _ in pr['plain'].values()))
    check('fix: no callee changes the caller frame', pr['fix'] and not any(c for c, _ in pr['fix'].values()))
    ints = ('fx_addr5', 'fx_pair', 'fx_agg', 'C::m', 'fx_coal', 'fx_read')   # r0 results (fx_f9 returns in fr0)
    check('fix: probe results equal the unpatched ones', all(pr['plain'].get(k, (0, None))[1] == pr['fix'].get(k, (0, 0))[1] for k in ints),
          str({k: (pr['plain'].get(k), pr['fix'].get(k)) for k in ints}))
    cv = {v: re.findall(r'SAVALUE fx_coal (-?\d+)', s) for v, s in res.items()}
    check('fx_coal value identical', cv['plain'] and cv['plain'] == cv['fix'], str(cv))
print(f'stackarg test: {len(FAILS)} failures')
sys.exit(1 if FAILS else 0)
