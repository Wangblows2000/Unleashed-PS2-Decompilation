/* host: hit rate of the dc_vm_peek memo (src/mem/dc_vmem.c xm) on upload-shaped peek spots: per texture a stub, a
 * block header and the records behind it (word-aligned addresses, some in one 32-byte line), every spot peeked once
 * per frame. Old form: 256 direct-mapped entries, index (va >> 5) ^ (va >> 14). New form: 256 sets x 4 ways, set from
 * ((va >> 2) * 0x9E3779B1) >> 24, round-robin replacement (the same index / replacement code as dc_vmem.c).
 * Checks: the new form never misses more than the old one, and with <= 400 spots it misses < 5 % once warm. */
#include <stdio.h>
#include <stdint.h>
#include <string.h>
#define XM_SETS 256u
#define XM_WAYS 4u
#define XM_H(va) ((((va) >> 2) * 0x9E3779B1u) >> 24)
static uint32_t rs = 12345;
static uint32_t rnd(void) { rs ^= rs << 13; rs ^= rs >> 17; rs ^= rs << 5; return rs; }
int main(void) {
    static uint32_t spots[4096], oldm[256], newm[XM_SETS][XM_WAYS];
    static uint8_t rr[XM_SETS];
    int bad = 0;
    for (unsigned ntex = 25; ntex <= 400; ntex *= 2) {
        unsigned n = 0;
        for (unsigned t = 0; t < ntex; t++) {
            uint32_t a = 0x01000000u + (rnd() % 0x180000u) * 16u;
            spots[n++] = a; spots[n++] = a + (t % 3 ? 48u : 32u);
            if (t % 3) spots[n++] = a + 64u;                 /* header + 16: the same 32-byte line as the header */
        }
        memset(oldm, 0, sizeof oldm); memset(newm, 0, sizeof newm); memset(rr, 0, sizeof rr);
        unsigned om = 0, nm = 0, olast = 0, nlast = 0;
        for (unsigned f = 0; f < 30; f++) {
            olast = nlast = 0;
            for (unsigned i = 0; i < n; i++) {
                uint32_t va = spots[i], h = ((va >> 5) ^ (va >> 14)) & 255u, k;
                if (oldm[h] != va) { oldm[h] = va; om++; olast++; }
                h = XM_H(va);
                for (k = 0; k < XM_WAYS && newm[h][k] != va; k++) ;
                if (k == XM_WAYS) { k = rr[h]; rr[h] = (uint8_t)((k + 1) & (XM_WAYS - 1)); newm[h][k] = va; nm++; nlast++; }
            }
        }
        printf("peekmemo_host: %u textures, %u spots: warm misses per frame old %u (%.0f %%), new %u (%.1f %%)\n", ntex, n, olast,
               100.0 * olast / n, nlast, 100.0 * nlast / n);
        if (nm > om || (n <= 400 && nlast * 20 > n)) bad++;
    }
    if (bad) printf("peekmemo_host: FAIL\n");
    return bad != 0;
}
