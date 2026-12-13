#!/usr/bin/env python3
"""The [kernel] thread's profile (tid 1 = the thread that ran main() = EE thread 1, the game's main loop).

usage: tools/prof/kthread.py SERIAL > OUT; tools/prof/symbolize.py OUT ELF [--fields A-B ...]
dc_prof.c prints, per window, "PROF K pc n" next to "PROF P pc n": the samples of each PC taken while tid 1 was the
current thread. This writes a copy of SERIAL whose PROF P records are the K records (P and R records dropped: they
count every thread; W / F / T / E and the other lines are kept), so symbolize.py's function / class tables become the
[kernel] thread's. Interrupt handlers are not sampled at all (KOS does not nest interrupts: a TMU1 tick that falls
inside a handler or an interrupt-masked section is taken at the next unmasked instruction of the interrupted thread)."""
import sys


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    out = sys.stdout
    nk = 0
    for raw in open(sys.argv[1], 'rb'):
        ln = raw.decode('latin-1')
        i = ln.find('PROF ')
        if i >= 0:
            k = ln[i + 5:i + 7]
            if k in ('P ', 'R '):
                continue
            if k == 'K ':
                ln = ln[:i] + 'PROF P ' + ln[i + 7:]
                nk += 1
        out.write(ln)
    if not nk:
        sys.stderr.write('kthread.py: no PROF K records (profiler older than integration8)\n')


if __name__ == '__main__':
    main()
