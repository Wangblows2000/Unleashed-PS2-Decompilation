/* Host codec library for 'DCZ3' / 'DCZ4' AFS streams (assets/tools/dczcodec.py builds and loads it with ctypes).
 * Encoder: the COLD.BIN page packer's two parsers (src/mem/tools/coldlz.c compress = lazy hash chains, compress_opt =
 * optimal parse under the LZ4 byte cost), the smaller result. Decoder: the runtime decoder itself
 * (src/platform/dc_lzs.c); dclz_compress verifies every stream with it, fed in small spans, before returning.
 * Build: cc -O2 -shared -fPIC assets/tools/dclz.c -o libdclz.so */
#define main coldlz_main_unused          /* coldlz.c is a program: take its static compressors, not its main */
#include "../../src/mem/tools/coldlz.c"
#undef main
#include "../../src/platform/dc_lzs.c"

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
    cs = compress(src, n, dst); cs2 = compress_opt(src, n, alt);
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
