#!/usr/bin/env python3
"""Order of the paged functions inside their 64 KiB pages for the 8 KiB instruction cache (src/mem/cold_order.txt).

Which page a function lies on, and in which tier, is decided elsewhere (tests/mem/coldexec.py, coldnext.py, ...) and stays:
a page is 8 times the instruction cache, so the order inside it already reaches every cache line. Used by order_text.py
--pages, which searches these orders together with the resident functions; run it last, on any cold_order.txt, in the tree
whose build/ made the ELF.

A function the traces run starts on a cache line: functions they never run fill the rest of the line behind it, so no
page grows. What finds no filler stays unaligned at the end of its page.

usage: cold_pages.py check ELF OLD_ELF     are the same functions on every page?"""
import bisect, collections, itertools, os, subprocess, sys
PORT = os.path.join(os.path.dirname(os.path.abspath(__file__)), '../..'); sys.path.insert(0, os.path.join(PORT, 'tests/mem'))
import coldsplit
ORDER = os.path.join(PORT, 'src/mem/cold_order.txt'); OBJS = os.path.join(PORT, 'build/game/objs.list')


def nm(elf):
    sy, n = {}, collections.Counter()
    for l in subprocess.run(['sh-elf-nm', '--defined-only', elf], capture_output=True, text=True, check=True).stdout.splitlines():
        a, _, k = l.split(None, 2); sy[k] = int(a, 16); n[k] += 1
    return {k: a for k, a in sy.items() if n[k] == 1 or k[:6] == '_func_'}


def fill(need, pool):
    """up to 3 never-run functions from pool {size mod 32: sizes, ascending} that fill `need` bytes mod 32; least bytes"""
    best = None
    for k in (1, 2, 3):
        for rs in itertools.combinations_with_replacement(sorted(r for r in pool if pool[r]), k):
            if sum(rs) % 32 != need: continue
            c = collections.Counter(rs)
            if any(len(pool[r]) < m for r, m in c.items()): continue
            pick = [x for r, m in c.items() for x in pool[r][:m]]; z = sum(p[0] for p in pick)
            if best is None or z < best[0]: best = (z, pick)
        if best: break
    if not best: return None
    for p in best[1]: pool[p[0] % 32].remove(p)
    return best[1]


class Pages:
    def __init__(self, elf, starts):
        """starts: sorted addresses of executed instructions"""
        self.lines = open(ORDER).read().splitlines(); rank = {}
        self.tiers = []                                              # [tier line, names]
        for l in self.lines:
            if l.startswith('#tier '): self.tiers.append([l, []])
            elif l.strip() and l[0] != '#' and self.tiers: self.tiers[-1][1].append(l.strip()); rank.setdefault(l.strip(), len(self.tiers) - 1)
        sy = nm(elf); files = [f for f in open(OBJS).read().split() if f.endswith('.o')]; defs = coldsplit.nm_defs(files); info = coldsplit.text_info(files)
        self.names = {}; seen = set(); seg = {}
        end = sy['__cold_game_end']
        for f in files:
            d = defs.get(f, []); a = min((sy[n] for n, z in d if z and n in sy), default=0); names = [n for n, _ in d if n in rank]
            z, al = info.get(f, {}).get('.text', (0, 1))
            if not 0x40000000 <= a < end or not names or not z or a in seen: continue
            seen.add(a); t = min(rank[n] for n in names); self.names[a] = sorted(names, key=lambda n: rank[n])
            seg.setdefault((t, a >> 16), []).append((a, (z + 3) & ~3, bisect.bisect_left(starts, a + z) - bisect.bisect_left(starts, a)))
        self.seg = []; loose = lost = 0
        for (t, p), us in sorted(seg.items()):
            us.sort(); run = [u for u in us if u[2]]
            if not run: self.seg.append((t, p, us, [], [])); continue
            pool = {}
            for u in us:
                if not u[2]: pool.setdefault(u[1] % 32, []).append((u[1], u[0]))
            for v in pool.values(): v.sort()
            a0 = us[0][0]; lead = fill(-a0 % 32, pool) if a0 % 32 else []
            if lead is None: self.seg.append((t, p, us, [], [])); lost += len(run); continue
            comp = []
            for u in sorted(run, key=lambda u: -u[2]):
                f = fill(-u[1] % 32, pool) if u[1] % 32 else []
                if f is None: loose += 1
                else: comp.append((u, f))
            self.seg.append((t, p, us, comp, [x[1] for x in lead])); assert (a0 + sum(x[0] for x in lead)) % 32 == 0
        print('cold_pages: %d functions on %d page parts, %d of them run in the traces; %d stay unaligned for want of a filler, %d where they are' % (
            sum(len(s[2]) for s in self.seg), len(self.seg), sum(1 for s in self.seg for u in s[2] if u[2]), loose, lost), flush=True)

    def units(self, group):
        """ilayout lines; one group per page part from `group` on"""
        r = []; self.group = {}
        for t, p, us, comp, lead in self.seg:
            if not comp: continue
            size = {u[0]: u[1] for u in us}; x = us[0][0] + sum(size[a] for a in lead); self.group[t, p] = group
            for u, f in sorted(comp, key=lambda c: c[0][0]):
                z = u[1] + sum(q[0] for q in f); r.append('%x %x %x c%x %d %d' % (u[0], u[1], x, u[0], group, z // 32 - (u[1] + 31) // 32)); x += z
            group += 1
        return r

    def write(self, found, path=ORDER):
        """found: {group: unit names in the order found}"""
        out = {}
        for t, p, us, comp, lead in self.seg:
            if comp:
                by = {u[0]: [u[0]] + [q[1] for q in f] for u, f in comp}
                o = lead + [a for n in found[self.group[t, p]] for a in by[int(n[1:], 16)]]; s = set(o); o += [u[0] for u in us if u[0] not in s]
            else: o = [u[0] for u in us]
            assert sorted(o) == [u[0] for u in us]; out.setdefault(t, []).extend(o)
        done = {n for v in self.names.values() for n in v}
        with open(path, 'w') as f:
            for l in self.lines:
                if l.startswith('#tier '): break
                f.write(l + '\n')
            for t, (l, names) in enumerate(self.tiers):
                w = [n for a in out.get(t, []) for n in self.names[a]]; f.write(l + '\n' + ''.join(n + '\n' for n in w + [n for n in names if n not in done]))


def check(new, old):
    a, b = nm(new), nm(old); names = {l.strip() for l in open(ORDER) if l[0] == '_'}
    moved = [n for n in names if n in a and n in b and 0x40000000 <= b[n] < b['__cold_game_end'] and a[n] >> 16 != b[n] >> 16]
    print('cold_pages: %d of %d functions changed their page%s' % (len(moved), len(names), ': ' + ' '.join(moved[:8]) if moved else ''))


if __name__ == '__main__':
    if len(sys.argv) != 4 or sys.argv[1] != 'check': sys.exit(__doc__)
    check(*sys.argv[2:])
