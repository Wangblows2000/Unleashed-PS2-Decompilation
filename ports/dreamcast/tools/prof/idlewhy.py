#!/usr/bin/env python3
"""Why is the CPU idle? Aggregates the PROF I idle-attribution lines of a PROF=1 run (src/prof/dc_prof.c): at every
sample taken in the KOS idle thread, each blocked EE / IOP kthread was recorded with its genwait message, its EE state
and the return addresses on its stack. Per thread: the share of idle samples it was blocked in each call chain.

usage: idlewhy.py SERIAL.txt ELF [--fields A-B] [--windows A-B] [--top N] [--depth N]
  --fields A-B: windows inside emulator fields A..B (as symbolize.py; e.g. the bench run window from input.log marks)
"""
import argparse, bisect, collections, os, subprocess, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import symbolize as S

EE_ST = {1: 'RUN', 2: 'READY', 4: 'WAIT', 8: 'SUSPEND', 0xC: 'WAITSUSP', 0x10: 'DORMANT'}
EE_TW = {0: '', 1: 'sleep', 2: 'sema'}


def ee_text(v):
    if not v:
        return 'not-EE'
    i, st, tw = v & 0xFF, (v >> 8) & 0xFF, (v >> 16) & 0xF
    t = 'ee%d %s' % (i, EE_ST.get(st, hex(st)))
    if st in (4, 0xC):
        t += ' %s' % EE_TW.get(tw, tw) + (' %d' % (v >> 24) if tw == 2 else '')
    for bit, name in ((20, 'native-wait'), (21, 'io'), (22, 'token'), (23, 'mutex')):
        if v >> bit & 1:
            t += ' ' + name
    return t


def parse(path):
    wins, cur = [], None
    for raw in open(path, 'rb'):
        ln = raw.decode('latin-1').rstrip('\r\n')
        i = ln.find('PROF ')
        if i < 0:
            continue
        t = ln[i:].split()
        try:
            k = t[1]
            if k == 'W':
                cur = dict(seq=int(t[2]), vbl=None, idle=0, ent=[], thr={})
            elif cur is None:
                continue
            elif k == 'F':
                cur['vbl'] = int(t[3])
            elif k == 'T':
                cur['thr'][int(t[2])] = ' '.join(t[4:])
            elif k == 'IN':
                cur['idle'] = int(t[2])
            elif k == 'I':
                nra = len(t) - 6
                v = [int(x, 16) for x in t[2:5 + nra]]
                cur['ent'].append((v[0], v[1], v[2], tuple(v[3:]), t[5 + nra]))
            elif k == 'E':
                wins.append(cur)
                cur = None
        except (ValueError, IndexError):
            pass
    return wins


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('serial'); ap.add_argument('elf')
    ap.add_argument('--fields', default=''); ap.add_argument('--windows', default='')
    ap.add_argument('--vbl-offset', type=int, default=0)
    ap.add_argument('--top', type=int, default=8); ap.add_argument('--depth', type=int, default=10)
    a = ap.parse_args()
    wins = parse(a.serial)
    acc = a.vbl_offset
    for w in wins:
        w['f0'] = acc; acc += w['vbl'] or 0; w['f1'] = acc
    if a.fields:
        lo, _, hi = a.fields.partition('-')
        lo = int(lo); hi = int(hi) if hi else 1 << 30
        wins = [w for w in wins if w['vbl'] is not None and lo <= w['f0'] and w['f1'] <= hi]
    if a.windows:
        lo, _, hi = a.windows.partition('-')
        lo = int(lo); hi = int(hi) if hi else 1 << 30
        wins = [w for w in wins if lo <= w['seq'] <= hi]
    if not wins or not any(w['ent'] for w in wins):
        sys.exit('no PROF I data in the selected windows (PROF=1 build with idle attribution?)')
    addrs, info = S.load_syms(a.elf)

    clo = chi = 0   # .cold bounds (aliases of function addresses, so not in load_syms' one-name-per-address table)
    for ln in subprocess.run(['sh-elf-nm', a.elf], capture_output=True, text=True).stdout.splitlines():
        p = ln.split()
        if len(p) == 3 and p[2] == '__cold_start': clo = int(p[0], 16)
        if len(p) == 3 and p[2] == '__cold_end': chi = int(p[0], 16)

    def sym(x):
        if not x:
            return ''
        pg = '@pg%d' % ((x - clo) >> 16) if clo <= x < chi else ''   # demand-paged .cold: 64 KiB page
        j = bisect.bisect_right(addrs, x) - 1
        if j < 0:
            return '%08x%s' % (x, pg)
        s, n = info[j]
        if s and x - addrs[j] >= s + 4:
            return '%08x%s' % (x, pg)
        return '%s+%x%s' % (n, x - addrs[j], pg)

    idle = sum(w['idle'] for w in wins)
    labels = {}
    for w in wins:
        labels.update(w['thr'])
    by_tid = collections.defaultdict(collections.Counter)
    for w in wins:
        for n, tid, ee, ra, msg in w['ent']:
            by_tid[tid][(ee, msg, ra[:a.depth])] += n
    print('idle samples %d in %d windows (seq %d-%d)' % (idle, len(wins), wins[0]['seq'], wins[-1]['seq']))
    for tid, c in sorted(by_tid.items(), key=lambda kv: -sum(kv[1].values())):
        tot = sum(c.values())
        print('\n== tid %d %s: blocked in %d of %d idle samples (%.1f%%)' % (tid, labels.get(tid, '?'), tot, idle,
                                                                           100.0 * tot / max(idle, 1)))
        # per EE state + message first, then chains
        st = collections.Counter()
        for (ee, msg, ra), n in c.items():
            st[(ee_text(ee), msg)] += n
        for (e, m), n in st.most_common(4):
            print('   %5.1f%%  %s  [%s]' % (100.0 * n / max(idle, 1), e, m))
        for (ee, msg, ra), n in c.most_common(a.top):
            print('   %5.1f%%  %s' % (100.0 * n / max(idle, 1), ' < '.join(sym(x) for x in ra if x)))
        # demand-paged .cold code on the blocked stack (a page-in in progress: the faulting function / its callers)
        cp, cf = collections.Counter(), collections.Counter()
        for (ee, msg, ra), n in c.items():
            cold = [x for x in ra if clo <= x < chi]
            if cold:
                cp[(cold[0] - clo) >> 16] += n; cf[sym(cold[0])] += n
        if cp:
            print('   cold on stack: %.1f%% of idle; pages %s' % (100.0 * sum(cp.values()) / max(idle, 1),
                  ' '.join('%d:%d' % kv for kv in cp.most_common(16))))
            print('   innermost cold frames: %s' % ', '.join('%s %d' % kv for kv in cf.most_common(a.top)))


if __name__ == '__main__':
    main()
