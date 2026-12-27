#!/bin/sh
# __wrap_memset's assembly entry (src/platform/dc_memfast.c) on the SH-4 interpreter sh4run.c: every length 0-80, offset 0-7 and four fill
# values against a byte loop, with the bytes around it, the returned pointer, the registers a callee keeps, and which calls go on to
# newlib / the block fill. Then faults in the assembly: each must show. usage (after . ./env.sh): sh tests/sh4/memset.sh
set -e
cd "$(dirname "$0")/../.."
O=$(mktemp -d "${TMPDIR:-/tmp}/memset.XXXXXX"); trap 'rm -rf "$O"' EXIT
gcc -O2 -w -o $O/sh4run tests/sh4/sh4run.c -lm
sed -n '/^__asm__(".section .text.__wrap_memset/,/^"	.previous/p' src/platform/dc_memfast.c > $O/set.inc; [ -s $O/set.inc ]
cat > $O/t.c <<'C'
#include "BARE"
#include "set.inc"
static int went;
static unsigned char *fill(unsigned char *d, int c, unsigned n) { for (volatile unsigned char *p = d; n--; ) *p++ = (unsigned char)c; return d; }
void *__real_memset(void *d, int c, unsigned n) { went = 1; return fill(d, c, n); }
void *dc_memfast_set(void *d, int c, unsigned n) { went = 2; return fill(d, c, n); }
extern void *__wrap_memset(void *, int, unsigned);
static unsigned char a[128] __attribute__((aligned(32))), b[128];
int main(int x, char **y) {
    static const int val[4] = { 0, 0xFF, 0x1A5, -128 };
    unsigned cases = 0, bad = 0, here = 0;
    for (int v = 0; v < 4; v++) for (unsigned o = 0; o < 8; o++) for (unsigned n = 0; n <= 80; n++) {
        for (unsigned i = 0; i < 128; i++) a[i] = b[i] = (unsigned char)(i * 37 + 11);
        fill(b + 16 + o, val[v], n); went = 0;
        register unsigned k8 __asm__("r8") = 0x11111111, k9 __asm__("r9") = 0x22222222, k14 __asm__("r14") = 0x33333333;
        __asm__ volatile("" : "+r"(k8), "+r"(k9), "+r"(k14));
        void *r = __wrap_memset(a + 16 + o, val[v], n);
        __asm__ volatile("" : "+r"(k8), "+r"(k9), "+r"(k14));
        int e = r != a + 16 + o || k8 != 0x11111111 || k9 != 0x22222222 || k14 != 0x33333333 || went != (n > 63 ? 2 : (o | n) & 3 ? 1 : 0);
        for (unsigned i = 0; i < 128; i++) e |= a[i] != b[i];
        cases++; bad += e; here += !went;
    }
    printf("%s %u cases, %u wrong, %u filled here\n", bad ? "FAIL" : "PASS", cases, bad, here);
    return 0;
}
C
sed -i "s|BARE|$PWD/tests/sh4/bare.c|" $O/t.c
run() { sh-elf-gcc -O1 -w -ml -m4-single -fno-builtin -fno-tree-loop-distribute-patterns -I$O -nostdlib -nostartfiles -Wl,-Ttext=0x8C010000,-e,__start -o $O/t.elf $O/t.c -lgcc && $O/sh4run $O/t.elf; }
r=$(run); echo "MEMSET $r"; case "$r" in PASS*) ;; *) exit 1;; esac
cp $O/set.inc $O/good; n=0
while IFS='|' read -r x y; do
    sed "s/$x/$y/" $O/good > $O/set.inc; ! cmp -s $O/good $O/set.inc || { echo "fault not applied: $x"; exit 1; }
    case "$(run 2>/dev/null || true)" in PASS*) echo "MEMSET FAIL: fault not seen: $x"; exit 1;; esac; n=$((n + 1))
done <<'X'
#63,r1|#59,r1
tst	#3,r0|tst	#1,r0
shll16	r2|shll8	r2
bf.s	1f|bt.s	1f
add	r3,r4|add	#0,r4
mov	r4,r0\\n"            |mov	r6,r0\\n"            
X
echo "MEMSET: $n faults seen"
