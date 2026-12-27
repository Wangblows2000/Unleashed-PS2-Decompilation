#!/usr/bin/env python3
"""Which literal pool words a run reads, in order: input of tools/litpack.py.

usage: litprof.py OUT.xz ELF TRACE[:PART] ...
TRACE: pairs of u32 (address, bytes) of the straight code runs a run went through; ELF: the one it ran. PART: use the first 1 / PART of
the file. A read is left out when the same word was read less than THIN instructions before. OUT: xz of text: the names (function,
value, which of the function's equal words), then per trace the reads as (instructions since the last one, name) in base 90."""
import bisect, collections, lzma, os, struct, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'lit'))
from elf_lit import Elf, parse
THIN = 2000
A = [chr(c) for c in range(35, 127) if c != 92][:90]
def num(x, w): return ''.join(A[x // 90 ** k % 90] for k in range(w - 1, -1, -1))
def reads(e, a, n, cache):
    r = []; o = e.off(a)
    if o is None: return r
    i = bisect.bisect_right(e.fv, a) - 1
    if i < 0 or a >= e.fn[i][0] + e.fn[i][1]: return r
    if i not in cache: cache[i] = parse(e, *e.fn[i])
    f = cache[i]
    if isinstance(f, str): return r
    for pc in range(a, a + n, 2):
        w = e.b[o + pc - a] | e.b[o + pc - a + 1] << 8
        if pc in f.L: r.append((i, f.L[pc]))
        elif w >> 12 == 9: r.append((i, pc + 4 + 2 * (w & 255) & ~3))
        elif w >> 8 == 0xC7: r.append((i, (pc & ~3) + 4 + 4 * (w & 255)))
    return r
def ident(e, i, t, cache):
    f = cache[i]; k = 'w%d' % ((t - f.v) // 4) if t not in f.move else e.key(t)   # fixed ones by place
    if k is None: return None
    if k[0] != 'w' or t in f.move:
        same = [x for x in f.move if e.key(x) == k]; k += ' %d' % same.index(t)
    else: k += ' 0'
    return e.at[f.v] + ' ' + k
def main():
    out, elf, *tr = sys.argv[1:]; e = Elf(elf); cache = {}; runs = {}; ids = {}; names = {}; body = []
    for x in tr:
        p, _, part = x.partition(':'); d = open(p, 'rb').read(); d = d[:len(d) // (8 * int(part or 1)) * 8]
        now = 0; seen = {}; last = 0; s = []
        for a, n in struct.iter_unpack('<II', d):
            k = (a, n)
            if k not in runs: runs[k] = reads(e, a, n, cache)
            for i, t in runs[k]:
                if now - seen.get(t, -THIN - 1) <= THIN: continue
                seen[t] = now
                if t not in ids: q = ident(e, i, t, cache); ids[t] = names.setdefault(q, len(names)) if q else None
                if ids[t] is None: continue
                s.append(num(min(now - last, 8099), 2) + num(ids[t], 3)); last = now
            now += n // 2
        body.append(''.join(s)); print(p, now, 'instructions', len(s), 'reads')
    txt = '\n'.join(names) + '\n\n' + '\n'.join(body) + '\n'
    open(out, 'wb').write(lzma.compress(txt.encode(), preset=9)); print(len(names), 'words,', os.path.getsize(out), 'bytes')
if __name__ == '__main__': main()
