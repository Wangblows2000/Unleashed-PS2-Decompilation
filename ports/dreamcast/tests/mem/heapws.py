#!/usr/bin/env python3
"""Game heap working set: which allocations own the ANON pages that cycle through zram, and how densely they are touched.

Joins the heap owner log of a HEAPLOG=1 build ("HL" lines, src/platform/dc_heapcfg.c) with src/mem's per-page lines of each
anon window: "anon: pg ... <va or page>:<restores>[:<4 KiB touch mask>] ..." (one mask bit per 4 KiB subpage, bit k =
va + k * 4 KiB). Without pg lines the per-window top-8 "anon: hot" pages are used (no masks); without HL lines the
>= 64 KiB "HEAP_ALLOC" lines (no frees). A window's live set = allocations live at its "anon: own" line plus those the
next HL dump prints (born up to 2 s later). Each page's restores go to the live allocations on its touched subpages, in
proportion to their bytes there (no mask: bytes on the page); the free bytes there go to the owners whose short-lived
allocations (HL S, same or next period) used the page, else to "(free)" (free-list walks, D5BE0).

usage: heapws.py SERIAL [--elf ELF] [--fields LO HI] [--windows A B] [--top N] [--live-out FILE]
  SERIAL: raw serial or run_flycast serial fields ("<field>\\t<line>"); --fields keeps that field range.
  --windows: anon window range (default: all after the last heap config switch). --live-out: final live set."""
import argparse, bisect, collections, re, shutil, subprocess, sys

ap = argparse.ArgumentParser()
ap.add_argument('serial')
ap.add_argument('--elf')
ap.add_argument('--fields', nargs=2, type=int)
ap.add_argument('--windows', nargs=2, type=int)
ap.add_argument('--top', type=int, default=25)
ap.add_argument('--live-out')
A = ap.parse_args()

HEAPN = ['HSM', 'STATIC', 'MESSAGE', 'PLAYER', 'CSD', 'PARTICLE', 'AREA1', 'AREA2', 'AREA3', 'AREA4', 'TEMP_SMALL', 'TEMP']
addrs, names = [], []
if A.elf:
    nm = subprocess.run([shutil.which('sh-elf-nm') or '/opt/toolchains/sh-elf/bin/sh-elf-nm', '-n', '--defined-only', A.elf],
                        capture_output=True, text=True).stdout
    for l in nm.splitlines():
        p = l.split()
        if len(p) >= 3 and p[1] in 'tTwW': addrs.append(int(p[0], 16)); names.append(p[2].lstrip('_'))
def sym(pc):
    if not pc: return '-'
    if not addrs: return '%08x' % pc
    i = bisect.bisect_right(addrs, pc) - 1
    return '%s+%x' % (names[i], pc - addrs[i]) if i >= 0 else '%08x' % pc

owners = {}                    # idx -> (heap, ra0, ra1)
live = {}                      # addr -> (size, owner)
heaps = []                     # (base, size) x 12 of the current config
keep = None                    # (lo, hi): HSM + STATIC, the heaps that survive a config switch
win = 0; period = lost = hl_lines = 0; hl_seen = have_pg = False
cfg_windows = []               # window current at each config switch
win_live = {}                  # window -> {addr: (size, owner)}
fill = None                    # window whose live set takes the A lines of the next dump
dumps_seen = 0
win_churn = collections.defaultdict(lambda: collections.defaultdict(lambda: [0, 0, set()]))   # window -> owner -> n, bytes, pages
win_pages = collections.defaultdict(list)       # window -> [(page, restores, mask or None, faulting pc)]
hot_pages = collections.defaultdict(list)

def area(va):
    for i, (b, s) in enumerate(heaps):
        if s and b <= va < b + s: return HEAPN[i]
    return 'img' if va < 0x9B0000 else 'oth'

def drop_switched():
    if keep is None: return
    for a in [a for a in live if not keep[0] <= a < keep[1]]: del live[a]

def lines():
    for l in open(A.serial, errors='replace'):
        l = l.rstrip('\r\n')
        if '\t' in l:
            f, t = l.split('\t', 1)
            if f.strip().isdigit():
                if A.fields and not A.fields[0] <= int(f) <= A.fields[1]: continue
                l = t
        yield l

ha_re = re.compile(r'HEAP_ALLOC (\w+) 0x([0-9A-Fa-f]+) -> 0x([0-9A-Fa-f]+) \(caller (?:0x)?([0-9a-fA-F]+)\)')
dh_re = re.compile(r'DC heap (\w+) +0x([0-9A-Fa-f]+) \+0x([0-9A-Fa-f]+)')
pg_re = re.compile(r'(?<![\w@])([0-9a-fA-F]{2,8}):(\d+)(?::([0-9a-fA-F]{1,4}))?(?![\w@])')
hot_re = re.compile(r' ([0-9a-f]{8}):(\d+)@([0-9a-f]{8})')
fallback_owner = {}
for l in lines():
    if l.startswith('HL '):
        hl_seen = True; hl_lines += 1
        p = l.split()
        k = p[1]
        if k == 'P':
            period = int(p[2], 16); lost = int(p[6], 16)
            dumps_seen += 1
            if dumps_seen == 2: fill = None              # the dump after the window line is done
        elif k == 'O': owners[int(p[2], 16)] = (int(p[3], 16), int(p[4], 16), int(p[5], 16))
        elif k == 'F':
            for a in p[2:]: live.pop(int(a, 16), None)
        elif k == 'A':
            for t in p[2:]:
                a, s, o = (int(x, 16) for x in t.split(','))
                live[a] = (s, o)
                if fill is not None: win_live[fill][a] = (s, o)
        elif k == 'S':
            for t in p[2:]:
                o, n, b, pgs = t.split(',')
                pg = {int(x, 16) for x in pgs.rstrip('+').split('.') if x}
                for w in (win, win + 1):                  # the period overlaps this window and the next
                    c = win_churn[w][int(o, 16)]
                    if w == win: c[0] += int(n, 16); c[1] += int(b, 16)
                    c[2] |= pg
        elif k == 'R':
            heaps = [tuple(int(x, 16) for x in t.split(',')) for t in p[3:15]]
            keep = (heaps[0][0], heaps[1][0] + heaps[1][1])
            drop_switched(); cfg_windows.append(win)
    elif l.startswith('anon: own w'):
        win = int(l.split()[2][1:])
        win_live[win] = dict(live); fill = win; dumps_seen = 0
    elif l.startswith('anon: pg'):
        have_pg = True
        for m in pg_re.finditer(l[8:]):
            v = int(m.group(1), 16)
            win_pages[win].append((v >> 16 if v >= 0x10000 else v, int(m.group(2)), int(m.group(3), 16) if m.group(3) else None, 0))
    elif l.startswith('anon: hot'):
        for m in hot_re.finditer(l.partition('| reuse')[0]):
            hot_pages[win].append((int(m.group(1), 16) >> 16, int(m.group(2)), None, int(m.group(3), 16)))
    elif not hl_seen and l.startswith('HEAP_ALLOC ') and 'BAD' not in l:
        m = ha_re.search(l)
        if m:
            key = (HEAPN.index(m.group(1)) if m.group(1) in HEAPN else 15, int(m.group(4), 16), 0)
            o = fallback_owner.setdefault(key, len(fallback_owner)); owners[o] = key
            live[int(m.group(3), 16)] = (int(m.group(2), 16), o)
    elif not hl_seen and l.startswith('DC heap '):
        m = dh_re.search(l)
        if m and m.group(1) in HEAPN:
            while len(heaps) < 12: heaps.append((0, 0))
            heaps[HEAPN.index(m.group(1))] = (int(m.group(2), 16), int(m.group(3), 16))
            keep = (heaps[0][0], heaps[1][0] + heaps[1][1])
    elif not hl_seen and l.startswith('DC heapcfg '):   # the new layout is not printed: only HSM / STATIC stay known
        drop_switched(); cfg_windows.append(win)
        if not l.startswith('DC heapcfg 0:'): heaps[2:] = [(0, 0)] * (len(heaps) - 2)

if not have_pg: win_pages = hot_pages               # fallback: top-8 restored pages per window, no masks
wins = sorted(w for w in win_pages if w in win_live)
if A.windows: wins = [w for w in wins if A.windows[0] <= w <= A.windows[1]]
elif cfg_windows: wins = [w for w in wins if w > cfg_windows[-1]]
if not wins: sys.exit('heapws: no anon windows with page lines selected')

def oname(o, short=False):
    if o is None: return '(free)'
    if o not in owners: return 'owner %x' % o
    h, r0, r1 = owners[o]
    s = '%s < %s' % (sym(r0), sym(r1))
    return s if short else '%-10s %s' % (HEAPN[h] if h < 12 else '?', s)

pages = collections.defaultdict(lambda: [0, 0, 0, 0, collections.Counter(), collections.Counter()])  # rs mask nsub nwin owners pcs
own_rs = collections.Counter(); own_pages = collections.defaultdict(set); own_bytes = collections.Counter()
own_touch = collections.Counter(); churn_tot = collections.defaultdict(lambda: [0, 0])
area_rs = collections.Counter(); area_pw = collections.Counter(); area_sub = collections.Counter(); area_pages = collections.defaultdict(set)
tot_rs = tot_sub = tot_pw = 0
for w in wins:
    lv = sorted((a, a + s, o) for a, (s, o) in win_live[w].items())
    starts = [x[0] for x in lv]
    ch = win_churn.get(w, {})
    for pg, rs, mask, pc in win_pages[w]:
        lo, hi = pg << 16, (pg + 1) << 16
        sub = [(lo + (k << 12), lo + ((k + 1) << 12)) for k in range(16) if mask is None or mask >> k & 1]
        ar = area(lo)
        P = pages[pg]; P[0] += rs; P[1] |= 0xFFFF if mask is None else mask; P[2] += len(sub); P[3] += 1
        if pc: P[5][pc] += rs
        tot_rs += rs; tot_sub += len(sub); tot_pw += 1
        area_rs[ar] += rs; area_pw[ar] += 1; area_sub[ar] += len(sub); area_pages[ar].add(pg)
        share = collections.Counter(); onpage = collections.Counter()
        i = max(bisect.bisect_right(starts, lo) - 1, 0)
        while i < len(lv) and lv[i][0] < hi:
            a, e, o = lv[i]; i += 1
            if e <= lo: continue
            onpage[o] += min(e, hi) - max(a, lo)
            for s0, s1 in sub: share[o] += max(0, min(e, s1) - max(a, s0))
        free = len(sub) * 4096 - sum(share.values())
        if free > 0:
            users = {o: c[1] / max(len(c[2]), 1) + 1 for o, c in ch.items() if pg in c[2]}
            u = sum(users.values())
            for o, b in users.items(): share[o] += free * b / u
            if not users: share[None] += free
        tsum = sum(share.values()) or 1
        for o, b in share.items():
            r = rs * b / tsum
            own_rs[o] += r; P[4][o] += r; own_touch[o] += b
            if b: own_pages[o].add(pg)
        for o, b in onpage.items(): own_bytes[o] += b
    for o, c in ch.items(): churn_tot[o][0] += c[0]; churn_tot[o][1] += c[1]

n = len(wins)
cyc = [pg for pg, P in pages.items() if P[0]]
print('heapws: windows w%d..w%d (%d)%s; pages from %s; owners from %s' % (wins[0], wins[-1], n,
      ', heap config switches at w' + ','.join(map(str, sorted(set(cfg_windows)))) if cfg_windows else '',
      'anon: pg' if have_pg else 'anon: hot (top 8 per window, no masks)',
      'HL (last period %d, lost %d, %d lines)' % (period, lost, hl_lines) if hl_seen else 'HEAP_ALLOC >= 64 KiB only (no frees)'))
print('pages: %d with restores, %d restores (%.1f/window), %.1f listed pages/window, %.1f of 16 subpages touched per listed page'
      % (len(cyc), tot_rs, tot_rs / n, tot_pw / n, tot_sub / max(tot_pw, 1)))
if have_pg:
    print('packing bound: the touched 4 KiB subpages of the listed pages fill %.1f pages per window' % (tot_sub / 16 / n))
print('area        pages  restores  subpages/page')
for ar in sorted(area_rs, key=lambda a: -area_rs[a]):
    print('  %-10s %5d  %8d  %5.1f' % (ar, len(area_pages[ar]), area_rs[ar], area_sub[ar] / max(area_pw[ar], 1)))
print('top owners by attributed restores; KiB per window on listed pages / on their touched subpages; churn count, KiB/window')
print('  restores pages  onpg  touch    churn  owner: heap, Heap_Alloc caller < next frame')
for o, r in own_rs.most_common(A.top):
    c = churn_tot.get(o, [0, 0])
    print('  %8.1f %5d %5.0f %6.0f %6d/%-5.0f %s' % (r, len(own_pages[o]), own_bytes[o] / 1024 / n, own_touch[o] / 1024 / n,
                                                 c[0], c[1] / 1024 / n, oname(o)))
print('top pages: page area restores mask(or) subpages/window | owners (restores) | faulting PCs')
for pg in sorted(cyc, key=lambda p: -pages[p][0])[:A.top]:
    P = pages[pg]
    print('  %04x %-10s %5d %04x %4.1f | %s | %s' % (pg, area(pg << 16), P[0], P[1], P[2] / max(P[3], 1),
          ', '.join('%s (%.0f)' % (oname(o, True), r) for o, r in P[4].most_common(3)),
          ' '.join('%s:%d' % (sym(pc), c) for pc, c in P[5].most_common(2))))
if A.live_out:
    with open(A.live_out, 'w') as f:
        for a in sorted(live):
            h, r0, r1 = owners.get(live[a][1], (0, 0, 0))
            f.write('%x %x %x %x %x\n' % (a, live[a][0], h, r0, r1))
