/* src/platform/dc_bits.c __ctzsi2 on the host: every bit alone, under every other bit, and random words, against a loop. */
#include <stdio.h>
#define __ctzsi2 port_ctz
#include "../../src/platform/dc_bits.c"
#undef __ctzsi2
int main(void) {
    unsigned long bad = 0, n = 0; unsigned r = 2463534242u;
    for (unsigned i = 0; i < 20000000; i++) {
        r ^= r << 13; r ^= r >> 17; r ^= r << 5;
        const unsigned x = i < 32 ? 1u << i : i < 1056 ? 1u << (i - 32) / 32 | 1u << i % 32 : r << i % 32;
        if (!x) continue;
        int k = 0; while (!(x >> k & 1)) k++;
        n++; bad += port_ctz(x) != k;
    }
    printf("bits_host: ctz of %lu words, %lu wrong\n", n, bad);
    return bad != 0;
}
