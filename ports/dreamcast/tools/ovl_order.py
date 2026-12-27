#!/usr/bin/env python3
"""Order of the enemy overlays' code behind the hot list, by enemy: src/platform/dc_overlay_order.txt (read by overlays.py image).

usage: ovl_order.py --img build/overlays/img --psdata build/psdata.bin --sets DIR [--bin DIR] [--steps N] [--out FILE] [--check SERIAL ..]
  --img   ENM_*.elf of a build (only the sizes of the functions; an older build will do), --sets: the unpacked files of the disc
          (set_stageNNN.one.d/*/area_*.set)
  --check serials with 'OVL: pi' lines (enemy pages from the disc): pages the functions named there lie on, link order against this order

ENM_DAY is 13 pages, ENM_NIGH 17. Behind the hot list the code stood in link order, so the enemies of one stage lay on nearly all pages; a page
that is first needed in play is a seek (0.12-0.2 s) on the faulting thread.
A type of object names three functions (cold_event.py types; the spinner's lie in the main program: its functions by name). What they reach
inside the overlay - a call, a function's address, a vtable or table the code names - belongs to the type. The sets of types a function belongs
to make the blocks; the order of the blocks is searched for the fewest pages a stage needs, all stages with the overlay counted alike.
No log is used. What no type reaches comes last, in address order."""
import argparse, collections, math, os, random, re, struct, subprocess, sys, types
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
sys.modules.setdefault('rabbitizer', types.ModuleType('rabbitizer'))     # overlays.py disassembles with it, nothing here does
import cold_event, overlays as ov
PORT = os.path.dirname(HERE); PLAT = os.path.join(PORT, 'src', 'platform'); PG = 0x10000; PS2 = cold_event.PS2
SYMS = os.path.join(PORT, '..', '..', 'config', 'symbols.txt')
NIGHT = lambda s: s[0] == '1' or s in ('044', '075')            # object lists that are played with ENM_NIGH

class Img:
    def __init__(o, name, bindir, imgdir, psdata, types):
        v = o.ovl = ov.Ovl(name, bindir); lo, hi, end = v.cstart, v.cend, v.fend; D = open(psdata, 'rb').read()
        def word(a): return v.w(a) if hi <= a < end - 3 else struct.unpack_from('<I', D, a - PS2)[0] if PS2 <= a <= PS2 + len(D) - 4 else 0
        o.name, o.size, o.at = name, collections.Counter(), {}
        for l in subprocess.run(['sh-elf-nm', '-S', os.path.join(imgdir, name + '.elf')], capture_output=True, text=True, check=True).stdout.splitlines():
            f = l.split(); m = len(f) == 4 and re.fullmatch(r'_func_([0-9A-F]{8})(\.\w+\.\d+)?', f[3])
            if not m: continue
            a = int(m[1], 16); o.size[a] += int(f[1], 16) + 3 & ~3
            if not m[2] or a not in o.at: o.at[a] = int(f[0], 16)
        F = o.F = sorted(o.at); fs = set(F); memo = {}; code = lambda x: x in fs or 0xD0000 <= x < 0x6FF1E4
        def table(x):                                            # vtable: type info, 0, functions; it ends where the next one's type info stands
            if x not in memo:
                out, a, miss, some = set(), x, 0, 0
                while miss < 4 and a - x < 0x400:
                    w = word(a)
                    if w in fs: out.add(w)
                    if code(w): miss = 0; some = 1
                    elif some and w >= 0x6FF200 and word(a + 4) == 0: break
                    else: miss += 1
                    a += 4
                memo[x] = out
            return memo[x]
        o.ends = {a: F[k + 1] if k + 1 < len(F) else hi for k, a in enumerate(F)}; ref = {}
        for a in F:
            r, up = set(), {}
            for p in range(a, o.ends[a], 4):
                w = v.w(p); op, rs, rt, im = w >> 26, w >> 21 & 31, w >> 16 & 31, w & 0xFFFF
                if op in (2, 3) and (w & 0x3FFFFFF) << 2 in fs: r.add((w & 0x3FFFFFF) << 2)
                elif op == 15: up[rt] = im << 16
                elif op in (9, 13) and rs in up:
                    c = up[rs] + (im if op == 13 else im - (im >> 15 << 16)) & 0xFFFFFFFF
                    if c in fs: r.add(c)
                    elif not c & 3 and (hi <= c < end or 0x6FF200 <= c < 0x872C00): r |= table(c)
            ref[a] = r
        o.stages = {t: [s for s in st if NIGHT(s) == (name == 'ENM_NIGH')] for t, (_, st) in types.items()}
        root = {t: [x for x in struct.unpack_from('<3I', D, r - PS2) if x in fs] for t, (r, _) in types.items() if t and t.startswith('ENM')}
        root = {t: r for t, r in root.items() if len(r) == 3}    # fewer: another overlay's type, an address of this one by chance
        if name == 'ENM_DAY':
            root['ENM_SPINNER'] = [int(m[1], 16) for m in (re.match(r'\w*EnmSpinner\w*_ENM_DAY = 0x(\w{8});', l) for l in open(SYMS)) if m and int(m[1], 16) in fs]
        o.reach = {}
        for t, r in root.items():
            if not o.stages.get(t): continue
            seen, todo = set(r), list(r)
            while todo: n = ref[todo.pop()] - seen; seen |= n; todo += n
            o.reach[t] = seen
        o.kinds = {a: frozenset(t for t, s in o.reach.items() if a in s) for a in F}
        o.all = sorted({s for t in o.reach for s in o.stages[t]})
        o.need = {s: set().union(*(o.reach[t] for t in o.reach if s in o.stages[t])) for s in o.all}
        o.front = ov.hot_closure(v, o.ends, ov.read_hot().get(name, {}))     # as the image link has it

def pages(o, order):
    pos, z = {}, 0
    for a in order:
        if (z & PG - 1) + o.size[a] > PG: z = (z | PG - 1) + 1
        pos[a] = z // PG; z += o.size[a]
    return pos

def search(o, steps):
    front = set(o.front); base = sum(o.size[a] for a in o.front); own = base // PG; B = collections.defaultdict(list)
    for a in o.F:
        if a not in front and o.kinds[a]: B[o.kinds[a]].append(a)
    blocks = [(sum(o.size[a] for a in v), sum(1 << i for i, s in enumerate(o.all) if any(s in o.stages[t] for t in k)), v) for k, v in B.items()]
    def cost(od):                                                 # sum over the pages of the stages that need one; the page the hot list ends on is there anyway
        z, page, u, c = base, own, 0, 0
        for i in od:
            n, s, _ = blocks[i]; e = (z + n - 1) // PG
            if z // PG != page:
                if page != own: c += u.bit_count()
                page, u = z // PG, 0
            u |= s
            while page < e:
                if page != own: c += u.bit_count()
                page += 1; u = s
            z += n
        return c + (u.bit_count() if page != own else 0)
    od = sorted(range(len(blocks)), key=lambda i: (-blocks[i][1].bit_count(), -blocks[i][1], blocks[i][2][0]))
    cur = cost(od); first = cur; best, r = (cur, od), random.Random(1)
    for n in range(steps):
        q = od[:]; i = r.randrange(len(q)); k = 1 if r.random() < .6 else r.randint(1, 5); seg = q[i:i + k]; del q[i:i + k]; j = r.randint(0, len(q)); q[j:j] = seg
        c = cost(q)
        if c <= cur or r.random() < math.exp((cur - c) / (3 * (1 - n / steps) + .02)):
            od, cur = q, c
            if c < best[0]: best = (c, q)
    print(f'{o.name}: {len(blocks)} blocks, pages a stage past the hot list: sorted {first / len(o.all):.2f}, searched {best[0] / len(o.all):.2f}')
    return [a for i in best[1] for a in blocks[i][2]], [a for a in o.F if a not in front and not o.kinds[a]]

def report(o, new):
    front = set(o.front); old = [a for a in sorted(o.at, key=o.at.get) if a not in front]; P = [pages(o, o.front + x) for x in (old, new)]
    lead = [{p[a] for a in o.front} for p in P]; tot = [0, 0]
    print(f'{o.name}: {len(o.F)} functions, {sum(o.size.values()) >> 10} KiB; hot list with callees {sum(o.size[a] for a in front) >> 10} KiB on {len(lead[0])} pages; {len(o.reach)} enemy types')
    for s in o.all:
        n = [len({p[a] for a in o.need[s]} - l) for p, l in zip(P, lead)]; tot = [x + y for x, y in zip(tot, n)]
        print(f'  stage {s}: {sum(o.size[a] for a in o.need[s] - front) >> 10:4d} KiB past the hot list, on {n[0]:2d} pages in link order, {n[1]:2d} in this order')
    print('  mean %.1f -> %.1f' % tuple(x / len(o.all) for x in tot)); return P

def check(imgs, P, serials):
    tot = [0, 0]
    for run in serials:
        plays, cur = [], None
        for l in open(run, errors='replace'):
            l = l.split('\t', 1)[-1]
            if l.startswith('cold: play start'): cur = set(); plays.append(cur)
            elif l.startswith('cold: play end'): cur = None
            m = re.match(r'OVL: pi \d+ (\w+) disc', l) if cur is not None else None
            if m: cur |= {(o.name, a) for o in imgs for a in o.F if o.at[a] <= int(m[1], 16) < o.at[a] + o.size[a]}
        for i, s in enumerate(plays):
            if not s: continue
            n = [len({(n, P[n][k][a]) for n, a in s}) for k in (0, 1)]; tot = [x + y for x, y in zip(tot, n)]
            print(f'{run.split("/")[-2]:12s} play {i + 1}: {n[0]} pages -> {n[1]}  ' + ' '.join(f'{a:06X}' for _, a in sorted(s)))
    if serials: print('all plays: %d -> %d' % tuple(tot))

def main():
    ap = argparse.ArgumentParser(); ap.add_argument('--img', required=True); ap.add_argument('--psdata', required=True); ap.add_argument('--sets', required=True)
    ap.add_argument('--bin', default=os.path.expanduser(os.environ.get('UNLEASHED_GAME', '~/Desktop/game') + '/PS2ROOT/BIN')); ap.add_argument('--steps', type=int, default=100000)
    ap.add_argument('--out', default=os.path.join(PLAT, 'dc_overlay_order.txt')); ap.add_argument('--check', nargs='*', default=[]); a = ap.parse_args()
    T = {n: (r, sorted(v)) for n, (r, v) in cold_event.types(a.psdata, a.sets).items()}; imgs, P, out = [], {}, []
    for n in ('ENM_DAY', 'ENM_NIGH'):
        o = Img(n, a.bin, a.img, a.psdata, T); typed, rest = search(o, a.steps); P[n] = report(o, typed + rest); imgs.append(o)
        out += [n + ' ' + ' '.join('%06X' % x for x in typed[i:i + 16]) for i in range(0, len(typed), 16)]
    open(a.out, 'w').write('# functions of the enemy overlays behind the hot list, grouped by enemy type for the fewest pages a stage needs (tools/ovl_order.py):\n'
                           '# NAME PS2-address ..; the image link places them in this order, functions not named here after them\n' + '\n'.join(out) + '\n')
    check(imgs, P, a.check)
if __name__ == '__main__': main()
