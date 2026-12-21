/* host: pvr_hash_update4 (src/pvr/pvr_hash_bulk.h) == pvr_hash_update for random lengths, offsets (alignment) and
 * stream splits. cc -O2 -Isrc/pvr tests/pvr/test_hash_bulk.c && ./a.out -> "HASHBULK: N cases, 0 differ" */
#include <stdio.h>
#include <stdlib.h>
#include "pvr_hash_bulk.h"
int main(void) {
    static uint8_t buf[70000];
    uint32_t r = 12345, bad = 0, n = 0;
    for (uint32_t i = 0; i < sizeof buf; i++) { r = r * 1103515245u + 12345u; buf[i] = (uint8_t)(r >> 16); }
    for (int t = 0; t < 20000; t++, n++) {
        r = r * 1103515245u + 12345u; const uint32_t off = (r >> 8) & 7;
        r = r * 1103515245u + 12345u; uint32_t len = t < 300 ? (uint32_t)t : (r >> 8) % 65536u;
        pvr_hash_t s0, s1; pvr_hash_init(&s0, len); pvr_hash_init(&s1, len);
        uint32_t at = 0;
        while (at < len) {                          /* the same random split for both */
            r = r * 1103515245u + 12345u; uint32_t k = (t & 1) ? len - at : 1 + (r >> 8) % 4097u;
            if (k > len - at) k = len - at;
            pvr_hash_update(&s0, buf + off + at, k); pvr_hash_update4(&s1, buf + off + at, k); at += k;
        }
        bad += pvr_hash_final(&s0) != pvr_hash_final(&s1);
    }
    printf("HASHBULK: %u cases, %u differ\n", n, bad);
    return bad != 0;
}
