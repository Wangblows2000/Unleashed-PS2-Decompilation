/* dc_zram: LZ codec + slot allocator for the compressed ANON page store. See dc_zram.h. */
#include "dc_zram.h"
#include <string.h>

#define HB 12
static uint16_t ht[1u << HB];   /* word index + 1 */

static inline uint32_t emit_len(uint8_t *op, uint32_t n) {   /* n >= 0, extension bytes after a nibble of 15 */
    uint8_t *s = op;
    while (n >= 255) { *op++ = 255; n -= 255; }
    *op++ = (uint8_t)n;
    return (uint32_t)(op - s);
}
uint32_t dc_lz_compress(const uint8_t *src, uint8_t *dst, uint32_t cap) {
    const uint32_t *w = (const uint32_t *)src;
    const uint32_t N = DC_ZR_PAGE / 4;
    uint8_t *op = dst, *end = dst + cap;
    uint32_t i = 0, anchor = 0, chk = N / 8;
    memset(ht, 0, sizeof ht);
    while (i + 2 < N) {
        if (i >= chk) {   /* sampled ratio check: output (pending literals included) ahead of the cap line by more than cap/4 -> give up now */
            if ((uint32_t)(op - dst + (i - anchor) * 4) * N > cap * i + (cap * N >> 2)) return 0;
            chk = i + N / 16;
        }
        uint32_t v = w[i], h = (v * 2654435761u) >> (32 - HB), c = ht[h];
        ht[h] = (uint16_t)(i + 1);
        if (c && w[c - 1] == v) {
            uint32_t m = c - 1, j = i + 1, k = m + 1;
            while (j < N && w[j] == w[k]) { j++; k++; }
            uint32_t lit = (i - anchor) * 4, ml = (j - i) * 4 - 4;
            if (op + 1 + lit / 255 + 1 + lit + 2 + ml / 255 + 1 > end) return 0;
            uint8_t *tok = op++;
            *tok = (uint8_t)((lit >= 15 ? 15 : lit) << 4 | (ml >= 15 ? 15 : ml));
            if (lit >= 15) op += emit_len(op, lit - 15);
            memcpy(op, src + anchor * 4, lit); op += lit;
            uint32_t off = (i - m) * 4;
            *op++ = (uint8_t)off; *op++ = (uint8_t)(off >> 8);
            if (ml >= 15) op += emit_len(op, ml - 15);
            i = j; anchor = j;
        } else i += 1 + ((i - anchor) >> 5);
    }
    {
        uint32_t lit = (N - anchor) * 4;
        if (op + 1 + lit / 255 + 1 + lit > end) return 0;
        uint8_t *tok = op++;
        *tok = (uint8_t)((lit >= 15 ? 15 : lit) << 4);
        if (lit >= 15) op += emit_len(op, lit - 15);
        memcpy(op, src + anchor * 4, lit); op += lit;
    }
    return (uint32_t)(op - dst);
}
void dc_lz_decompress(const uint8_t *ip, uint32_t n, uint8_t *dst) {
    const uint8_t *iend = ip + n;
    uint8_t *op = dst;
    for (;;) {
        uint32_t tok = *ip++, lit = tok >> 4, ml = tok & 15;
        if (lit == 15) { uint32_t b; do { b = *ip++; lit += b; } while (b == 255); }
        memcpy(op, ip, lit); op += lit; ip += lit;
        if (ip >= iend) break;
        uint32_t off = ip[0] | (uint32_t)ip[1] << 8;
        ip += 2;
        if (ml == 15) { uint32_t b; do { b = *ip++; ml += b; } while (b == 255); }
        ml += 4;
        const uint8_t *m = op - off;
        if (off >= ml) { memcpy(op, m, ml); op += ml; }
        else if (off == 4) {                       /* repeat of one word: the common run of zeros / a fill value */
            uint32_t a = m[0] | (uint32_t)m[1] << 8 | (uint32_t)m[2] << 16 | (uint32_t)m[3] << 24;
            uint32_t *dw = (uint32_t *)op;
            if (!((uintptr_t)op & 3)) { for (uint32_t q = 0; q < ml; q += 4) *dw++ = a; op += ml; }
            else { while (ml--) { *op = op[-4]; op++; } }
        } else { while (ml--) { *op = *m++; op++; } }
    }
}

/* ---- slots ---- */
#define NZF 192
#define NCLS 10
/* class c: cls_n[c] slots of cls_sz(c) bytes per 64 KiB zframe (32-byte multiples). Slot counts, not power-of-two sizes:
 * a 17-21 KiB page takes a third of a frame, not half of one (the old 24 KiB class held 2 slots: 32 KiB per page). */
static const uint8_t cls_n[NCLS] = { 32, 16, 10, 8, 7, 6, 5, 4, 3, 2 };
static inline uint32_t cls_sz(int c) { return (65536u / cls_n[c]) & ~31u; }
typedef struct { uint32_t f, mask; uint8_t cls, nfree, nslots; } zf_t;   /* mask: bit set = slot free */
static zf_t zf[NZF];
static uint32_t nzf_used;

static int cls_of(uint32_t len) {
    for (int c = 0; c < NCLS; c++) if (len <= cls_sz(c)) return c;
    return -1;
}
static inline uint16_t mk(int z, int s) { return (uint16_t)(((z + 1) << 5) | s); }
static inline uint8_t *slot_p(int z, int s) { return (uint8_t *)(uintptr_t)zf[z].f + (uint32_t)s * cls_sz(zf[z].cls); }
int dc_zr_slot(uint32_t len, uint16_t *h, uint8_t **p) {
    int c = cls_of(len);
    if (c < 0) return 0;
    for (int z = 0; z < NZF; z++) {
        if (!zf[z].f || zf[z].cls != c || !zf[z].mask) continue;
        int s = __builtin_ctz(zf[z].mask);
        zf[z].mask &= ~(1u << s); zf[z].nfree--;
        *h = mk(z, s); *p = slot_p(z, s);
        return 1;
    }
    return 0;
}
void dc_zr_addframe(uint32_t p1, uint32_t len, uint16_t *h, uint8_t **p) {
    int c = cls_of(len), z = 0;
    while (z < NZF && zf[z].f) z++;
    if (z == NZF || c < 0) { *h = 0; *p = 0; return; }
    uint32_t n = cls_n[c];
    zf[z].f = p1; zf[z].cls = (uint8_t)c; zf[z].nslots = (uint8_t)n; zf[z].nfree = (uint8_t)(n - 1);
    zf[z].mask = (n >= 32 ? 0xFFFFFFFFu : (1u << n) - 1) & ~1u;
    nzf_used++;
    *h = mk(z, 0); *p = slot_p(z, 0);
}
uint8_t *dc_zr_ptr(uint16_t h) { return slot_p((h >> 5) - 1, h & 31); }
uint32_t dc_zr_free(uint16_t h) {
    int z = (h >> 5) - 1, s = h & 31;
    zf[z].mask |= 1u << s; zf[z].nfree++;
    if (zf[z].nfree == zf[z].nslots) { uint32_t f = zf[z].f; zf[z].f = 0; nzf_used--; return f; }
    return 0;
}
uint32_t dc_zr_frames(void) { return nzf_used; }
