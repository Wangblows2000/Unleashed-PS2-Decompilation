#!/usr/bin/env python3
"""EE scheduling across native waits (docs/ABI_AUDIT.md section 31): tests/audit/eesched/harness.c runs
src/platform/dc_ps2k_thread.c on the host against a coroutine model of KOS (stub/), randomized and in the b29 / pager /
di / zap / cond scenarios, and the unpatched module must reproduce the b29 starvation (CRI server threads woken by the
INTC dispatcher never run while the main thread loops in native waits). Also runs tools/audit/native_waits.py.
If the tree does not have ee_preempt.patch yet it is applied to a temporary copy (and reverse-applied for the
unpatched build when it is integrated). Output under build-abi/eesched/. usage: run.py [--quick]"""
import os, shutil, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
PORT = os.path.dirname(os.path.dirname(os.path.dirname(HERE)))
PATCH = os.path.join(PORT, 'tools', 'audit', 'patches', 'ee_preempt.patch')
FILES = ['src/platform/dc_ps2k_thread.c', 'src/platform/dc_ps2k.h', 'src/platform/dc_ps2kernel.c',
         'src/platform/dc_stackguard.h', 'Makefile']
OUT = os.path.join(PORT, 'build-abi', 'eesched')
fails = []


def check(ok, what, det=''):
    print(('ok   ' if ok else 'FAIL ') + what + ('' if ok else f'  [{det}]'))
    if not ok:
        fails.append(what)


def tree(src_root, dst, reverse=False, apply=False):
    for f in FILES:
        os.makedirs(os.path.dirname(os.path.join(dst, f)), exist_ok=True)
        shutil.copy(os.path.join(src_root, f), os.path.join(dst, f))
    if apply or reverse:
        r = subprocess.run(['patch', '-s', '-p3', '-d', dst] + (['-R'] if reverse else []) + ['-i', PATCH],
                           capture_output=True, text=True)
        if r.returncode:
            print(r.stdout + r.stderr)
            sys.exit(f'FAIL cannot {"reverse-" if reverse else ""}apply {PATCH}')
    return os.path.join(dst, 'src', 'platform')


def build(plat, exe, orig):
    cmd = ['gcc', '-O1', '-g', '-w', '-I' + os.path.join(HERE, 'stub'), '-I' + plat,
           f'-DDC_THREAD_C="{os.path.join(plat, "dc_ps2k_thread.c")}"'] + (['-DORIG'] if orig else []) + \
          [os.path.join(HERE, 'harness.c'), '-o', exe]
    r = subprocess.run(cmd, capture_output=True, text=True)
    check(r.returncode == 0, f'harness compiles ({"unpatched" if orig else "patched"} module)', r.stderr[-800:])
    return r.returncode == 0


def run(exe, *a):
    r = subprocess.run([exe] + [str(x) for x in a], capture_output=True, text=True, timeout=600)
    out = [l for l in r.stdout.splitlines() if not l.startswith('ps2k: ')]
    return r.returncode, out


def main():
    quick = '--quick' in sys.argv
    os.makedirs(OUT, exist_ok=True)
    os.environ.setdefault('TMPDIR', os.path.join(PORT, 'build-abi', 'tmp'))
    integrated = 'dc_ps2k_nblock_begin' in open(os.path.join(PORT, FILES[0])).read()
    with tempfile.TemporaryDirectory(dir=OUT) as td:
        new = tree(PORT, os.path.join(td, 'new'), apply=not integrated)
        old = tree(PORT, os.path.join(td, 'old'), reverse=integrated) if integrated else os.path.join(PORT, 'src', 'platform')
        print(f'info ee_preempt.patch {"integrated" if integrated else "not integrated: applied to a temporary copy"}')
        k = open(os.path.join(new, 'dc_ps2kernel.c')).read()
        h = open(os.path.join(HERE, 'harness.c')).read()
        for ln in ['void ps2_di(void) { (void)irq_disable(); if (thd_current == dc_ee_run_k) dc_ee_run_di = 1; }',
                   '    if (thd_current == dc_ee_run_k) { dc_ee_run_di = 0; if (dc_ps2k_pending) dc_ps2k_thread_poll(); }']:
            check(ln in k and ln in h, f'dc_ps2kernel.c DI / EI matches the harness model: {ln.strip()[:70]}')
        check('        if (dc_ps2k_pending) dc_ps2k_thread_poll();' in k, 'dc_ps2kernel.c ps2_syscall polls on return (harness PENDING_POLL)')
        mk = open(os.path.join(new, '..', '..', 'Makefile')).read()
        check('GAME_WRAPS += genwait_wait mutex_unlock' in mk, 'Makefile wraps genwait_wait and mutex_unlock in the game link')
        hn, ho = os.path.join(OUT, 'h_new'), os.path.join(OUT, 'h_orig')
        if not (build(new, hn, False) and build(old, ho, True)):
            print(f'eesched test: {len(fails)} failures')
            return 1
        rc, out = run(ho, 'b29', 1, 100000)
        check(rc == 0 and any('starved' in l for l in out), 'unpatched module reproduces b29: woken CRI server threads starve behind native waits',
              '\n'.join(out[-3:]))
        seeds = 3 if quick else 6
        for sc in ('b29', 'pager', 'di', 'zap', 'cond'):
            for s in range(1, seeds + 1):
                rc, out = run(hn, sc, s, 150000)
                check(rc == 0, f'scenario {sc} seed {s}', '\n'.join(l for l in out if l.startswith('FAIL'))[:600] or out[-1:])
        cov = {}
        for s in range(1, (6 if quick else 24) + 1):
            rc, out = run(hn, 'random', s, 300000)
            check(rc == 0, f'random seed {s}', '\n'.join(l for l in out if l.startswith('FAIL'))[:600])
            for l in out:
                if 'coverage:' in l:
                    for part in l.split('coverage:')[1].split(','):
                        n, v = part.rsplit(' ', 1)
                        cov[n.strip()] = cov.get(n.strip(), 0) + int(v)
        print('info random coverage: ' + ', '.join(f'{n} {v}' for n, v in cov.items()))
        check(all(cov.get(n, 0) > 0 for n in ('preempted-in-native-wait', 'mutex-wait steps', 'inherited', 'zap', 'mlost', 'DI-deferred')),
              'random runs exercise every mechanism (native-wait preemption, mutex inheritance, deferred terminate, DI)', cov)
    nw = os.path.join(PORT, 'tools', 'audit', 'native_waits.py')
    r = subprocess.run([sys.executable, nw, '--root', PORT], capture_output=True, text=True)
    check(r.returncode == 0, 'native_waits: every non-mutex native wait is signalled by an IRQ, a timeout or a non-EE thread',
          '\n'.join(l for l in r.stdout.splitlines() if l.startswith('FAIL'))[:600] or r.stderr[-300:])
    print(f'eesched test: {len(fails)} failures')
    return 1 if fails else 0


if __name__ == '__main__':
    sys.exit(main())
