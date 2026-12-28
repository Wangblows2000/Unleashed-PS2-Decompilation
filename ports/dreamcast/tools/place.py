#!/usr/bin/env python3
"""Fixed cache indexes of the listed functions and objects (src/gametext/text_order.txt; docs/SH4_PERF.md "Placement of the hot functions").

  place.py secs OUT OBJ|LIB...    OBJ, section, size, alignment of every .text.X / .data.X / .rodata.X / .bss.X section (coldsplit.py --sections:
                                  what outgrew its slot is taken out before the link, so nothing behind it moves). Written only when it changed.
  place.py check ELF PLACED [HOLE [LIMIT]]
                                  every placed item of coldsplit.py's PLACED lies at its offset, .hotdata ends where .bss starts, on 16 KiB;
                                  exit 1 with the items that do not.  HOLE: the padding left in front of .hotdata may be 2 KiB; more: the
                                  number of .bss bytes that fits is written there, exit 3 (coldsplit.py and the link again; HOLE = - then).
                                  LIMIT: highest _end, so that no merge takes the KOS heap's last KiB unseen
  place.py names ORDER OBJ...     before the game units are compiled: exit 1 where the link would stop 40 minutes later: a listed .bss / .data object that is
                                  no section of its own any more (moved into a structure, an alias), a .data one that is gone or outgrew its slot.
                                  Names in no object at all are only told (another build option may have them)
"""
import concurrent.futures, os, re, subprocess, sys
RE = os.environ.get('SH_ELF_READELF', 'sh-elf-readelf')


def lines(cmd, files, n=400, check=True):
    """the lines cmd prints about the files, in their order; at most n files a process, a process per CPU (one alone waited two minutes for
    the 13,000 game objects). Never one file alone behind others: readelf names a file only when it has several"""
    k = -(-len(files) // n); cut = [len(files) * i // k for i in range(k + 1)] if k else []
    with concurrent.futures.ThreadPoolExecutor(os.cpu_count()) as ex:
        for r in ex.map(lambda i: subprocess.run(cmd + files[cut[i]:cut[i + 1]], capture_output=True, text=True, check=check).stdout, range(k)): yield from r.splitlines()


def secs(out, files):
    r = []; cur = None
    for l in lines([RE, '-SW'], files, 50):
        if l.startswith('File: '):
            cur = l[6:].strip(); m = re.search(r'\(([^()]+)\)$', cur); cur = 'lib:' + m.group(1) if m else os.path.basename(cur); continue
        p = l.replace('[ ', '[').split()
        if len(p) > 7 and p[0][0] == '[' and re.match(r'\.(text|data|rodata|bss)\.', p[1]) and int(p[5], 16): r.append('%s\t%s\t%x\t%s' % (cur, p[1], int(p[5], 16), p[-1]))
    s = '\n'.join(r) + '\n'
    if not os.path.exists(out) or open(out).read() != s: open(out, 'w').write(s)


def check(elf, placed, hole_f=None, limit=None):
    sec = {}; at = {}; glob = {}; stem = ''
    for l in subprocess.run([RE, '-SW', elf], capture_output=True, text=True, check=True).stdout.splitlines():
        p = l.replace('[ ', '[').split()
        if len(p) > 6 and p[0][0] == '[' and p[1][0] == '.' and re.fullmatch(r'[0-9a-f]{8}', p[3]): sec[p[1]] = (int(p[3], 16), int(p[5], 16))
    for l in subprocess.run([RE, '-sW', elf], capture_output=True, text=True, check=True).stdout.splitlines():
        p = l.split()
        if len(p) < 8 or not p[0].endswith(':') or p[6] in ('UND', 'ABS', 'Ndx'): 
            if len(p) == 8 and p[3] == 'FILE': stem = os.path.splitext(os.path.basename(p[7]))[0]
            continue
        n = p[7][1:] if p[7][0] == '_' else p[7]; a = int(p[1], 16)
        at.setdefault(n, set()).add(a)
        if p[4] == 'LOCAL': at.setdefault(stem + '.o:' + n, set()).add(a)
        else: glob.setdefault(n, set()).add(a)
    bad = []; n = {}; gone = 0; bss = sec['.bss'][0]
    hd = sec.get('.hotdata')
    if hd and (hd[0] + hd[1] != bss or bss & 0x3FFF): bad.append('.hotdata %x + %x does not end at .bss %x on a 16 KiB boundary' % (hd[0], hd[1], bss))
    base = {'t': sec['.text'][0], 'g': sec['.text'][0], 'b': bss, 'd': bss - 0x4000}
    gone_l = []; slid = {}                                                      # kind: bytes the linker's garbage collection took out in front, in the same slot
    for l in open(placed):
        if l[:2] == 'x ': gone_l.append(l[2:].strip()); continue                 # outgrew its slot (size/room): coldsplit.py put it behind the list
        k, name, off, size = l.split(); size = 0 if size == '-' else int(size); w = base[k] + int(off, 16); a = at.get(name) or glob.get(name.rpartition('.o:')[2])
        if not a: gone += 1; slid[k] = slid.get(k, 0) + size + 3 * (size > 0); bad += ['data %s is not in the ELF' % name] if k == 'd' else []; continue      # collected by --gc-sections or a name of an assembler file ('-': in no object, nothing stood there)
        n[k] = n.get(k, 0) + 1
        if w in a: slid[k] = 0
        elif k == 'b' and any(w - slid.get(k, 0) <= x < w for x in a): continue           # a small one behind collected ones: it moved up by at most their bytes
        if w not in a and not (k in 'gd' and any(w < x < w + size for x in a)):   # g: a function behind others of its group, d: behind small ones of the same section
            bad.append('%s (%s bytes) is at %s, its place is %x' % (name, size, ' '.join('%x' % x for x in sorted(a)[:3]), w))
    end = min(glob['end']); used = [sec[x] for x in ('.data', '.got', '.holebss') if x in sec]; top = max(x + y for x, y in used); left = (hd[0] if hd else bss) - top
    print('order_check: %d items at their place%s, %d behind the list%s; %d bytes of .bss in the padding, %d left; _end %x: %d KiB of RAM behind it'
          % (sum(n.values()) - len(bad), ' (%d native, %d game, %d .bss, %d data; %d not in the ELF)' % (n.get('t', 0), n.get('g', 0), n.get('b', 0), n.get('d', 0), gone), len(gone_l), ': ' + ', '.join(gone_l) if gone_l else '',
             sec['.holebss'][1] if '.holebss' in sec else 0, left, end, (0x8D000000 - end) >> 10))
    if bad: sys.exit('order_check: %d items are not where text_order.txt puts them:\n  %s' % (len(bad), '\n  '.join(bad[:20])))
    if hole_f and hole_f != '-' and left > 2048:
        had = sec['.holebss'][1] if '.holebss' in sec else 0; want = (had + left - 1024) % 0x4000 & ~31; was = int(open(hole_f).read()) if os.path.exists(hole_f) else 0
        if want != was: open(hole_f, 'w').write('%d\n' % want); print('place: padding: %d bytes of .bss instead of %d: link again' % (want, was)); sys.exit(3)
        print('place: no more .bss objects fit into the padding')
    if limit and end > int(limit, 16): sys.exit('place: _end is %x, the limit is %s (Makefile END_LIMIT): %d bytes too much .text / .data / .bss. Free some, or raise the limit knowingly' % (end, limit, end - int(limit, 16)))


def names(order, files):
    KIND = {'b': ('.bss.',), 'd': ('.data.rel.ro.local.', '.data.rel.ro.', '.data.', '.rodata.')}
    base = lambda n: re.sub(r'\.\d+$', '', n)
    size = {}; sym = {}; cur = ''
    for l in lines([RE, '-sSW'], files, 50):
        if l.startswith('File: '): cur = os.path.basename(l[6:].strip()); continue
        p = l.replace('[ ', '[').split()
        if len(p) > 7 and p[0][0] == '[' and re.match(r'\.(data|rodata|bss)\.', p[1]): size[cur, p[1]] = int(p[5], 16)
        elif len(p) == 8 and p[0].endswith(':') and p[6].isdigit(): sym.setdefault((cur, base(p[7].lstrip('_'))), p[7])
    objs = {o for o, _ in size}; bad = []; gone = []; slots = []
    for l in open(order):
        n, _, off = l.split('#')[0].strip().lstrip('+').partition(' @'); k = {'bss': 'b', 'dat': 'd'}.get(n[:3])
        if not k or ':' not in n: continue
        o, _, v = n.partition(':')[2].rpartition('.o:'); o = o and o + '.o'
        if o and o not in objs: continue                                               # a library's or a generated object's: not compiled yet
        hit = [z for (f, s), z in size.items() if (not o or f == o) and any(s.startswith(q) and base(s[len(q):]) == base(v) for q in KIND[k])]
        if off and k == 'd': slots.append((int(off, 16), n, hit[0] if len(hit) == 1 else 0))
        if hit: continue
        alias = [f for f, s in sym if s == base(v.lstrip('_')) and (not o or f == o)]
        if alias: bad.append('%s is no section of its own in %s any more (part of a structure?): list the structure' % (n, alias[0]))
        elif o and k == 'd': bad.append('%s is gone from the object: drop its line' % n)
        elif o: gone.append(n)
    for a, b in zip(slots, slots[1:] + [(0x4000, 'the end', 0)]):
        if a[0] + a[2] > b[0]: bad.append('%s has %d bytes, its slot %d' % (a[1], a[2], b[0] - a[0]))
    print('list_check: %s: %d fault(s)%s' % (order, len(bad), '; in no object: ' + ', '.join(gone) if gone else ''))
    if bad: sys.exit('  ' + '\n  '.join(bad))


if __name__ == '__main__':
    if len(sys.argv) > 3 and sys.argv[1] == 'secs': secs(sys.argv[2], sys.argv[3:])
    elif len(sys.argv) > 3 and sys.argv[1] == 'names': names(sys.argv[2], sys.argv[3:])
    elif 4 <= len(sys.argv) <= 6 and sys.argv[1] == 'check': check(*sys.argv[2:])
    else: sys.exit(__doc__)
