#!/bin/bash
# tests/vu1/qcopy.sh [dc_vu1.c]: dc_vu1.c's qcopy (text cut out of the source) compiled for SH-4 and run in a small interpreter of the instructions it uses: every start in a line, 1 to 40 qwords,
# source 8-byte aligned or not.  MOVCA.L fills the rest of its line with rubbish, as the chip may.  BREAK=1 (no first qword alone) must FAIL.
set -e
cd "$(dirname "$0")/../.."; S=${1:-src/platform/dc_vu1.c}; T=$(mktemp -d); trap 'rm -r "${T:?}"' EXIT
{ echo '#include <stdint.h>'; echo '#define DC_VU_SH4'; sed -n '/^static inline void qcopy(/,/^}/p' "$S"; echo 'void f(uint32_t *d, const uint32_t *s, uint32_t n) { qcopy(d, s, n); }'; } > $T/t.c
[ -z "$BREAK" ] || sed -i 's/if ((uintptr_t)d & 16) {/if (0) {/' $T/t.c
sh-elf-gcc -O2 -ml -m4-single -fomit-frame-pointer -c $T/t.c -o $T/t.o; sh-elf-objdump -d --no-show-raw-insn $T/t.o > $T/t.dis
python3 - $T/t.dis <<'P'
import re, sys, random
I = {}; order = []
for l in open(sys.argv[1]):
    m = re.match(r'\s*([0-9a-f]+):\s+(\S+)\s*(.*)', l)
    if m: a = int(m[1], 16); I[a] = (m[2], m[3].split('!')[0].strip()); order.append(a)
M32 = 0xffffffff
class E(Exception): pass
def run(d, s, n, mem):
    r = [0xBAD0BAD0] * 16; r[4], r[5], r[6] = d, s, n; r[15] = 0x9000; fr = [0] * 16; st = {'T': 0, 'sz': 0}; pc = order[0]; cnt = 0
    def rd(a):
        if a & 3: raise E('address %x' % a)
        return mem.get(a, 0xEEEEEEEE)
    def wr(a, v):
        if a & 3: raise E('address %x' % a)
        mem[a] = v & M32
    def args(o): return [x.strip() for x in re.findall(r'@\([^)]*\)|[^,]+', o)]
    def ex(op, o):
        A = args(o); R = lambda x: int(x.strip('@+-r'))
        if op == 'nop': return
        if op == 'fschg': st['sz'] ^= 1
        elif op == 'pref': pass
        elif op == 'movca.l':
            a = r[R(A[1])]
            for k in range(8): mem[(a & ~31) + 4 * k] = random.getrandbits(32)
            wr(a, r[0])
        elif op.startswith('fmov'):
            x, y = A
            if x[0] == '@':
                a = r[R(x)]; k = int(re.sub(r'\D', '', y))
                if st['sz']:
                    if a & 7 or k & 1: raise E('fmov.d %x fr%d' % (a, k))
                    fr[k] = rd(a); fr[k + 1] = rd(a + 4)
                else: fr[k] = rd(a)
                if x[-1] == '+': r[R(x)] += 8 if st['sz'] else 4
            elif y[0] == '@':
                k = int(re.sub(r'\D', '', x)); w = 8 if st['sz'] else 4
                if '-' in y: r[R(y)] -= w
                a = r[R(y)]
                if st['sz'] and (a & 7 or k & 1): raise E('fmov.d %x' % a)
                wr(a, fr[k])
                if st['sz']: wr(a + 4, fr[k + 1])
            else: raise E(op + o)
        elif op == 'mov.l':
            x, y = A
            def ea(z):
                m = re.match(r'@\((\d+),r(\d+)\)', z)
                return r[int(m[2])] + int(m[1]) if m else r[R(z)]
            if x[0] == '@':
                v = rd(ea(x))
                if x[-1] == '+': r[R(x)] += 4
                r[R(y)] = v
            else:
                v = r[R(x)]
                if y.startswith('@-'): r[R(y)] -= 4
                wr(ea(y), v)
        else:
            v = int(A[0][1:]) if A[0][0] == '#' else r[R(A[0])]; k = R(A[-1])
            if op == 'mov': r[k] = v & M32
            elif op == 'add': r[k] = (r[k] + v) & M32
            elif op == 'and': r[k] &= v & M32
            elif op == 'or': r[k] |= v & M32
            elif op == 'tst': st['T'] = int(r[k] & v & M32 == 0)
            elif op == 'dt': r[k] = (r[k] - 1) & M32; st['T'] = int(r[k] == 0)
            elif op == 'shlr': st['T'] = r[k] & 1; r[k] >>= 1
            elif op == 'shll2': r[k] = r[k] << 2 & M32
            elif op == 'shll': st['T'] = r[k] >> 31; r[k] = r[k] << 1 & M32
            elif op == 'shad' or op == 'shld':
                c = v - (1 << 32) if v >> 31 else v; r[k] = r[k] << c & M32 if c >= 0 else r[k] >> -c
            elif op == 'cmp/eq': st['T'] = int(r[k] == v & M32)
            else: raise E('unknown ' + op + ' ' + o)
    while cnt < 5000:
        cnt += 1; op, o = I[pc]; nx = order[order.index(pc) + 1] if order.index(pc) + 1 < len(order) else None
        if op == 'rts':
            ex(*I[nx])
            if st['sz']: raise E('FPSCR.SZ left set')
            if r[15] != 0x9000: raise E('stack')
            return
        if op in ('bt', 'bf', 'bt.s', 'bf.s', 'bra'):
            t = int(o.split()[0], 16); go = op == 'bra' or st['T'] == (op[1] == 't')
            if op in ('bt.s', 'bf.s', 'bra'):
                ex(*I[nx]); pc = t if go else order[order.index(nx) + 1]
            else: pc = t if go else nx
            continue
        ex(op, o); pc = nx
    raise E('no end')
bad = 0; N = 0; random.seed(1)
for n in range(1, 41):
    for dq in range(4):
        for so in (0, 4, 8, 16, 24, 28):
            d, s = 0x1000 + 16 * dq, 0x4000 + so; mem = {a: random.getrandbits(32) for a in range(0xF80, 0x1400, 4)}; mem.update({a: random.getrandbits(32) for a in range(0x4000, 0x4400, 4)})
            want = dict(mem); want.update({d + 4 * i: mem[s + 4 * i] for i in range(4 * n)}); N += 1
            try: run(d, s, n, mem)
            except E as e: print('n %d d %x s %x: %s' % (n, d, s, e)); bad += 1; continue
            if any(mem[a] != v for a, v in want.items()):
                bad += 1
            if bad > 3: break
print('QCOPY: %d copies, %d wrong: %s' % (N, bad, 'FAIL' if bad else 'PASS')); sys.exit(bad != 0)
P
