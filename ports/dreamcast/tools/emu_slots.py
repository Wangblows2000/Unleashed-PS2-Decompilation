#!/usr/bin/env python3
"""Keep the emulator slot count (dcport-flycast.slots, read live by tools/input/run_script.py) at what memory allows.

usage: emu_slots.py [--max N] [--min N] [--keep MiB] [--io PCT] [--for SECONDS]
Opens one slot at a time, only when a whole emulator (NEED) still fits after what the running ones have yet to grow.
Below --min emulators the build and --keep reserves do not count: a slot opens when the memory free now still takes a
whole emulator plus FLOOR (user 2026-12-23: the Deck runs 4 at once). One copy per machine (flock). Six emulators at a fixed cap took the Deck down on 2026-12-22; three left it idle."""
import argparse, fcntl, os, sys, time
NEED = 650    # MiB the next emulator grows to: the default core, flycast-keep, or flycast-model-keep (380 at most)
OLD = 1450    # MiB a core without kept blocks grows to
SETTLED, MORE = 300, 150   # after SETTLED seconds it has its size (300 to 1450 MiB by core and program): expect MORE MiB at most
FLOOR = 300   # MiB that stay free below --min
BUILD = 1500  # MiB kept for a running make (compiler, linker, converters)
a = argparse.ArgumentParser(); a.add_argument('--max', type=int, default=5); a.add_argument('--min', type=int, default=0); a.add_argument('--keep', type=int, default=900)
a.add_argument('--io', type=float, default=101); a.add_argument('--for', dest='secs', type=int, default=0); a = a.parse_args()
D = os.environ.get('XDG_RUNTIME_DIR') or '/run/user/%d' % os.getuid()
one = open(D + '/dcport-emu-slots.lock', 'w')
try: fcntl.flock(one, fcntl.LOCK_EX | fcntl.LOCK_NB)
except OSError: sys.exit(0)

def emus():   # MiB each running emulator may still take
    out = []
    for p in os.listdir('/proc'):
        if not p.isdigit(): continue
        try:
            if not open('/proc/%s/comm' % p).read().startswith('flycast-headles'): continue
            m = sum(int(l.split()[1]) for l in open('/proc/%s/status' % p) if l.startswith(('VmRSS', 'VmSwap'))) // 1024
            age = float(open('/proc/uptime').read().split()[0]) - int(open('/proc/%s/stat' % p).read().rsplit(')', 1)[1].split()[19]) / os.sysconf('SC_CLK_TCK')
            need = NEED if b'-keep/' in open('/proc/%s/cmdline' % p, 'rb').read() else OLD
            out.append(min(MORE, max(0, need - m)) if age > SETTLED else max(0, need - m))
        except (OSError, ValueError): pass
    return out

def comms():
    for p in os.listdir('/proc'):
        if p.isdigit():
            try: yield open('/proc/%s/comm' % p).read().strip()
            except OSError: pass

def held(k):
    f = open('%s/dcport-flycast.%d' % (D, k), 'a')
    try: fcntl.flock(f, fcntl.LOCK_EX | fcntl.LOCK_NB); return False
    except OSError: return True
    finally: f.close()

last = None; t0 = time.time()
while True:
    e = emus(); avail = next(int(l.split()[1]) for l in open('/proc/meminfo') if l.startswith('MemAvailable')) // 1024
    io = float(open('/proc/pressure/io').readline().split('avg60=')[1].split()[0]) if os.path.exists('/proc/pressure/io') else 0
    mem = float(open('/proc/pressure/memory').readline().split('avg60=')[1].split()[0]) if os.path.exists('/proc/pressure/memory') else 0
    busy = [k for k in range(a.max) if held(k)]
    room = avail - sum(e) - NEED * max(0, len(busy) - len(e))   # a held slot whose emulator is not up yet
    low = len(busy) < a.min and room >= NEED + FLOOR and mem < 20   # room before the build reserve
    if any(c == 'make' for c in comms()): room -= BUILD
    free = [k for k in range(a.max) if k not in busy]
    ok = free and (not busy or low or (room >= NEED + a.keep and io < a.io and mem < 10))
    n = free[0] + 2 if ok else 0        # ordinary runs use slots 0..n-2: exactly one is free; 0 = none may start
    tmp = D + '/dcport-flycast.slots.new'; open(tmp, 'w').write('%d\n' % n); os.replace(tmp, D + '/dcport-flycast.slots')
    if (n, len(busy)) != last: print(time.strftime('%H:%M:%S'), 'running', len(busy), 'room', room, 'io', io, 'mem', mem, '-> slots', n, flush=True); last = (n, len(busy))
    if a.secs and time.time() - t0 > a.secs: break
    time.sleep(5)
