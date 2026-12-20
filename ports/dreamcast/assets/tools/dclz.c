/* Host codec library for 'DCZ3' / 'DCZ4' AFS streams (assets/tools/dczcodec.py builds and loads it with ctypes).
 * Encoder: the COLD.BIN page packer's two parsers (src/mem/tools/coldlz.c compress = lazy hash chains, compress_opt =
 * optimal parse under the LZ4 byte cost), the smaller result, run as dclz_lazy / dclz_opt below: the same parses and
 * output bytes (tests/gdrom/host_lzenc.c compares them on every stream of a real AFS), with the match search made
 * cheap: a candidate that cannot beat the best match so far is rejected on one byte (or one word while no match of
 * 4 bytes exists), and match lengths are compared 8 bytes at a time. Decoder: the runtime decoder itself
 * (src/platform/dc_lzs.c); dclz_compress verifies every stream with it, fed in small spans, before returning.
 * Build: cc -O2 -shared -fPIC assets/tools/dclz.c -o libdclz.so */
#define main coldlz_main_unused          /* coldlz.c is a program: take its static compressors, not its main */
#include "../../src/mem/tools/coldlz.c"
#undef main
#include "../../src/platform/dc_lzs.c"

/* ---- coldlz.c's parsers with a cheaper match search (identical output) ---- */
static inline uint32_t ld32u(const uint8_t *p) { uint32_t v; memcpy(&v, p, 4); return v; }
/* common prefix of a and b, at most max bytes (8 at a time on a little-endian host) */
static inline uint32_t mlen(const uint8_t *a, const uint8_t *b, uint32_t max) {
    uint32_t l = 0;
#if defined(__BYTE_ORDER__) && __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
    while (l + 8 <= max) {
        uint64_t x, y;
        memcpy(&x, a + l, 8); memcpy(&y, b + l, 8);
        if (x != y) return l + ((uint32_t)__builtin_ctzll(x ^ y) >> 3);
        l += 8;
    }
#endif
    while (l < max && a[l] == b[l]) l++;
    return l;
}
/* = coldlz.c best(): candidates are visited in the same order and counted the same (DEPTH); one with s[j + bl] !=
 * s[i + bl] has a match of at most bl bytes, which best() would not take either (bl < n - i inside the loop) */
static uint32_t fbest(const uint8_t *s, uint32_t n, uint32_t i, uint32_t *off) {
    uint32_t bl = 0, max = n - i;
    if (i + 4 > n) return 0;
    int32_t j = head[h4(s + i)];
    for (int d = 0; j >= 0 && d < DEPTH; d++, j = prev_[j]) {
        if (s[j + bl] != s[i + bl]) continue;
        uint32_t l = mlen(s + j, s + i, max);
        if (l > bl) { bl = l; *off = i - (uint32_t)j; if (l == max || l >= NICE) break; }
    }
    return bl >= 4 ? bl : 0;
}
/* = coldlz.c compress() */
static uint32_t dclz_lazy(const uint8_t *s, uint32_t n, uint8_t *dst) {
    outb o = { dst, 0 };
    memset(head, 0xFF, sizeof head);                     /* every entry -1 */
    uint32_t i = 0, a = 0;
    while (i < n) {
        uint32_t off = 0, l = fbest(s, n, i, &off);
        if (l) {
            uint32_t off2 = 0, l2;
            ins(s, n, i);
            l2 = fbest(s, n, i + 1, &off2);
            if (l2 > l + 1) { i++; continue; }
            emit(&o, s + a, i - a, l, off);
            for (uint32_t k = 1; k < l; k++) ins(s, n, i + k);
            i += l; a = i;
        } else { ins(s, n, i); i++; }
    }
    if (a < n || !o.n) emit(&o, s + a, n - a, 0, 0);
    return o.n;
}
/* = coldlz.c compress_opt(): the same cost updates from the same candidates (the h4 chain, DEPTH entries, newest
 * first). A candidate is skipped at once when it cannot be longer than bestl: its byte at bestl differs, or, while
 * bestl < 4, its first word (a match under 4 bytes is not taken there either). Level chains on longer prefixes
 * (8 .. 128 bytes, a DEPTH bound by bucket position) halved the chain steps on the AFS but not the time (2026-12-20,
 * interleaved host timing): not kept. */
static uint32_t dclz_opt(const uint8_t *s, uint32_t n, uint8_t *dst) {
    memset(head, 0xFF, sizeof head);
    for (uint32_t i = 0; i <= n; i++) cost_[i] = 0xFFFFFFFFu;
    cost_[0] = 0; lrun_[0] = 0;
    uint32_t skip = 0;
    for (uint32_t i = 0; i < n; i++) {
        if (cost_[i] != 0xFFFFFFFFu) {
            uint32_t r = lrun_[i], c = cost_[i] + 1 + (r == 0) + (lenbytes(r + 1) > lenbytes(r));
            if (c < cost_[i + 1]) { cost_[i + 1] = c; from_[i + 1] = i; moff_[i + 1] = 0; lrun_[i + 1] = r + 1; }
            if (i + 4 <= n && i >= skip) {
                int32_t j = head[h4(s + i)];
                uint32_t bestl = 0, max = n - i, si = ld32u(s + i);
                for (int d = 0; j >= 0 && d < DEPTH; d++, j = prev_[j]) {
                    if (bestl < 4 ? ld32u(s + j) != si : s[j + bestl] != s[i + bestl]) continue;
                    uint32_t l = mlen(s + j, s + i, max);
                    if (l <= bestl || l < 4) continue;
                    for (uint32_t m = bestl < 4 ? 4 : bestl + 1; m <= l; m++) {
                        if (m >= NICE && m < l) m = l;
                        uint32_t mc = cost_[i] + (r == 0) + 2 + lenbytes(m - 4);
                        if (mc < cost_[i + m]) { cost_[i + m] = mc; from_[i + m] = i; moff_[i + m] = i - (uint32_t)j; lrun_[i + m] = 0; }
                    }
                    bestl = l;
                    if (l >= NICE) { skip = i + l; break; }
                    if (i + l == n) break;
                }
            }
        }
        ins(s, n, i);
    }
    static uint32_t st[PAGE + 1]; uint32_t ns = 0;
    for (uint32_t i = n; i > 0; i = from_[i]) st[ns++] = i;
    outb o = { dst, 0 };
    uint32_t pos = 0, a = 0;
    while (ns) {
        uint32_t e = st[--ns];
        if (moff_[e]) { emit(&o, s + a, pos - a, e - pos, moff_[e]); a = e; }
        pos = e;
    }
    if (a < n || !o.n) emit(&o, s + a, n - a, 0, 0);
    return o.n;
}

typedef struct { const uint8_t *p; uint32_t left, span; } dclz_src;
static int dclz_refill(void *user, const uint8_t **p, size_t *n) {
    dclz_src *s = user;
    uint32_t k = s->left < s->span ? s->left : s->span;
    if (!k) return 1;
    *p = s->p; *n = k; s->p += k; s->left -= k;
    return 0;
}
/* out[0, olen) from stream in[0, ilen), input handed over in spans of `span` bytes (0: one span). 0 ok. */
int dclz_decompress(const uint8_t *in, uint32_t ilen, uint8_t *out, uint32_t olen, uint32_t span) {
    dclz_src s = { in, ilen, span ? span : ilen };
    return dc_lzs_decode(out, olen, 0, 0, dclz_refill, &s) == (long)olen ? 0 : -1;
}
/* src[0, n) (n <= 64 KiB) -> dst (capacity >= 2 * 64 KiB); returns the stream size, 0 on error (too long, or the
 * runtime decoder did not reproduce the input). */
uint32_t dclz_compress(const uint8_t *src, uint32_t n, uint8_t *dst) {
    static uint8_t alt[PAGE * 2], chk[PAGE + 64];
    uint32_t cs, cs2, k;
    if (!n || n > PAGE) return 0;
    cs = dclz_lazy(src, n, dst); cs2 = dclz_opt(src, n, alt);
    if (cs2 < cs) { memcpy(dst, alt, cs2); cs = cs2; }
    for (k = 0; k < 3; k++) {            /* whole, 7-byte spans (every boundary case), a head */
        uint32_t want = k == 2 ? n / 2 + 1 : n;
        if (want > n) want = n;
        memset(chk, 0xA5, sizeof chk);
        if (dclz_decompress(dst, cs, chk, want, k == 1 ? 7 : 0) || memcmp(chk, src, want)) return 0;
        for (uint32_t g = want; g < want + 64 && g < sizeof chk; g++) if (chk[g] != 0xA5) return 0;
    }
    return cs;
}
