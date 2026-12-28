"""hidden_merge.py A.hid B.hid OUT.hid [new]: the cells of A, and of B those that A has not; new: only the latter.  A with itself: the same table without lists nothing refers to"""
import sys, struct; import hidden_turn as HT; from hidtab import table
def dec(f):
    t = open(f, 'rb').read(); cod, R, L, no = HT.read(t); nv = [struct.unpack_from('<2H', t, 16 + 4 * i) for i in range(len(cod))]; o = []
    for r in R:
        p = r[2]; n = L[p]; p += 1; h = {}
        for _ in range(n):
            m, k = L[p], L[p + 1]; p += 2
            if k == 255: h[m] = None
            else: h[m] = int.from_bytes(L[p:p + k], 'little'); p += k
        p = r[3]; o.append([(((r[0] >> 20) & 1023) - 512, ((r[0] >> 10) & 1023) - 512, (r[0] & 1023) - 512), r[1], h, list(L[p + 1:p + 1 + L[p]])])
    return nv, o, no
a, A, no = dec(sys.argv[1]); b, B, _ = dec(sys.argv[2]); assert a == b
def same(x, y): f = lambda R: sorted(map(repr, ([list(r[0]), r[1], sorted(r[2].items()), sorted(r[3])] for r in R))); return f(x) == f(y)
for n, R in ((1, A), (2, B)):
    open(sys.argv[3], 'wb').write(table(no, a, [tuple(r) for r in R])); assert same(dec(sys.argv[3])[1], R), 'decoding is not exact'
for r in B:
    for q in A:
        if q[0] == r[0]: r[1] &= ~q[1]
A = [r for r in B if r[1]] if len(sys.argv) > 4 else A + [r for r in B if r[1]]; t = table(no, a, [tuple(r) for r in A]); open(sys.argv[3], 'wb').write(t); print(len(A), 'records', sum(bin(r[1]).count('1') for r in A), 'cells', len(t), 'bytes')
