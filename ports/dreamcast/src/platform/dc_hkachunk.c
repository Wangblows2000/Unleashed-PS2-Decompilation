/* Decoded wavelet blocks of Havok animations kept between updates (host test tests/asm_c/test_hkachunk.sh).
 *
 * hkaWaveletSkeletalAnimation::sampleTracks (func_00540010: anim, tracks, out, hkaChunkCache *; time f12) samples two
 * neighbouring frames of one block (anim+0x24 frames of every track) but decodes the whole block for it, because the
 * game passes no cache (a3 = 0): 78 tracks an update at night, the same block 87-100 % of the time (g67 n3c). With a
 * cache Havok's own path func_0053FE40 (anim, frame, tracks, &cache) returns the decoded block instead of the temporary
 * one; func_00540010 only reads it. Here func_00540010 gets a cache object (its address is only a tag) and
 * func_0053FE40 is native for it: a block decoded earlier is returned as it is, else func_0053FD00 decodes into the
 * arena (as the original does into an allocated chunk). A block that does not fit (or whose size is no power of two, where the
 * transform writes past it, or whose data is outside the game heap) returns 0: func_00540010 then decodes into its temporary block.
 * A block is the function of the animation words the decoder reads and of the data at anim+0x54, which is loaded data:
 * the entry keeps those words and the first 32 bytes of the block, all compared on a hit, and dies when a game heap free
 * or layout covers the data (dc_csdmemo_freed). The VU0 registers the decoder writes (vf7-vf11, ACC, only by its 8-bit path: all or none)
 * come back with it.
 * Two frames in one block (the usual case) are sampled here straight from the kept block: no temporary blocks, and
 * the interpolation runs inside the unpacking of func_0053F2A0. Everything else takes the original with the cache.
 * Arena: 32 KiB, used as a ring (4-8 KiB a block, two animations while blending). */
#include <stdint.h>
#include <string.h>

#define S32(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define HC_ARENA 0x8000u
#define U8(a) (*(volatile uint8_t *)(uintptr_t)(a))
typedef float __attribute__((may_alias)) hc_f;
#define HC_N 8u
#define HC_ARGS uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2, uint32_t t3, \
    float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19
#define HC_REST t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19
#define BLK_BASE 0x00872C7Cu   /* game heap block base / size (gp-0x52F4 / -0x52F0) */
#define BLK_SIZE 0x00872C80u
typedef struct { uint32_t data, block, size, key[9], src[8], off, vu, vf[6][4]; } hc_e;   /* size 0: free */
static uint8_t hc_mem[HC_ARENA] __attribute__((aligned(32)));
static hc_e hc_tab[HC_N];
static uint32_t hc_pos, hc_next;
uint32_t dc_hkachunk_live;     /* entries that may be valid: the free hook looks no further at 0 */
static uint32_t hc_lo, hc_hi;  /* the lowest and highest data address of the entries that may be valid */
extern float dc_vu0_vf[32][4], dc_vu0_acc[4];

static void hc_span(uint32_t data) {
    if (!dc_hkachunk_live) { hc_lo = hc_hi = data; dc_hkachunk_live = 1; return; }
    if (data < hc_lo) hc_lo = data;
    if (data > hc_hi) hc_hi = data;
}
void dc_hkachunk_freed(uint32_t lo, uint32_t hi) {   /* every game heap free: nearly all lie outside the span (each entry is lines of its own) */
    if (!dc_hkachunk_live || hi <= hc_lo || lo > hc_hi) return;
    dc_hkachunk_live = 0;
    for (hc_e *e = hc_tab; e < hc_tab + HC_N; e++) {
        if (e->size && e->data >= lo && e->data < hi) e->size = 0;
        if (e->size) hc_span(e->data);
    }
}
/* the words of the animation the decoder reads: +0x24 block size, +0x28 / +0x29 (one word), +0x30, +0x34, +0x38, +0x44,
 * +0x4C, +0x54; and the track count */
static inline uint32_t hc_key(uint32_t *k, uint32_t an, uint32_t tracks) {
    uint32_t d = 0;
#define HC_K(i, v) { const uint32_t v_ = (v); d |= k[i] ^ v_; k[i] = v_; }
    HC_K(0, S32(an + 0x24)) HC_K(1, S32(an + 0x28) & 0xFFFFu) HC_K(2, S32(an + 0x30)) HC_K(3, S32(an + 0x34))
    HC_K(4, S32(an + 0x38)) HC_K(5, S32(an + 0x44)) HC_K(6, S32(an + 0x4C)) HC_K(7, an) HC_K(8, tracks)
    return d;
}
static inline uint32_t hc_src(uint32_t *s, uint32_t p) {
    uint32_t d = 0;
    p &= ~3u;
    for (uint32_t i = 0; i < 8; i++) { const uint32_t v = S32(p + 4 * i); d |= s[i] ^ v; s[i] = v; }
    return d;
}

/* ---- the decoder of a block, func_0053FA20 (desc, out): every track's n values (n = the block's frames).
 * desc: +0 tracks, +4 n, +8 u8 raw values, +9 u8 width of all or +0x14 a byte a track, +0xC offsets, +0x10 scales, +0x18 data. A track's data: its raw floats, a bit a value
 * (1: the code of zero), the other values' codes as a little-endian bit stream. The original makes a byte buffer of all codes (0x5465C0), floats of that (0x5469F0) and the
 * wavelet's inverse in place, a copy a level (0x547380, 0x5470A0); here the codes become floats at once and a level is written interleaved.
 * Same operations in the same order, products rounded, but: a product with a power of two is exact, so FMAC does it (not below 2^-126); products with the coefficients that are 0
 * (tables 0x819400 / 0x819480) are left out, so a zero may have the other sign. The rest (first use of the tables, sizes, widths and codes the game's data does not have):
 * the original. */
uint32_t __real_func_0053FA20(uint32_t, uint32_t);
#define HC_FS(a) (*(hc_f *)(uintptr_t)(a))
#define HC_P2(s, c, x) __builtin_fmaf((c), (x), (s))        /* s + c x, c a power of two */
#ifdef __sh__
#define HC_LINE(q) do { register uint32_t z_ __asm__("r0") = 0; __asm__ __volatile__("movca.l %0,@%1" : : "z"(z_), "r"(q) : "memory"); } while (0)
#else
#define HC_LINE(q) ((void)(q))
#endif
/* the values 0-7 from the first eight coefficients */
static __attribute__((noinline)) void hc_first(hc_f *restrict o, const hc_f *restrict d) {
    const float d1 = d[1], d2 = d[2], d3 = d[3], d4 = d[4], d5 = d[5], d6 = d[6], d7 = d[7], d0 = d[0];
    float a, b;
    o[0] = HC_P2(HC_P2(HC_P2(d0, -0.5f, d1), -0.5f, d2), -0.5f, d4);
    a = HC_P2(HC_P2(HC_P2(d0, -0.25f, d1), 0.0625f, d2), -0.0625f, d3) + 0.625f * d4;
    o[1] = HC_P2(a, -0.125f, d5);
    a = d0 + 0.625f * d2;
    o[2] = HC_P2(HC_P2(HC_P2(a, -0.125f, d3), -0.25f, d4), -0.25f, d5);
    a = HC_P2(d0, 0.25f, d1) + 0.1875f * d2;
    a = a + -0.1875f * d3;
    a = HC_P2(a, -0.125f, d4) + 0.75f * d5;
    o[3] = HC_P2(a, -0.125f, d6);
    b = HC_P2(HC_P2(d0, 0.5f, d1), -0.25f, d2);
    o[4] = HC_P2(HC_P2(HC_P2(b, -0.25f, d3), -0.25f, d5), -0.25f, d6);
    a = HC_P2(HC_P2(b, 0.25f, d3), -0.125f, d5) + 0.75f * d6;
    o[5] = HC_P2(a, -0.125f, d7);
    b = HC_P2(b + 0.75f * d3, -0.25f, d6);
    o[6] = HC_P2(b, -0.25f, d7);
    o[7] = b + 0.75f * d7;
}
/* a level: s values lo and s differences hi -> 2 s values o */
static inline __attribute__((always_inline)) void hc_level(hc_f *restrict o, const hc_f *restrict lo, const hc_f *restrict hi, uint32_t s) {
    float h = hi[0], v;
    hc_f *q = o;
    const hc_f *l = lo, *g = hi;
    uint32_t i = s - 1;
    *q = HC_P2(*l++, -0.5f, h); g++;
    do { const float h1 = *g++, sum = h + h1; q += 2; h = h1; *q = HC_P2(*l++, -0.25f, sum); } while (--i);
    q = o; g = hi; i = s - 1; v = *q;
    do { const float v1 = q[2], sum = v + v1; v = v1; q[1] = HC_P2(*g++, 0.5f, sum); q += 2; } while (--i);
    q[1] = *g + v;
}
/* a track's 8-bit codes, a multiple of four, as the original's VU0 path has them: c + s q, in w c = (1 + c) - 1.  cq: the codes.  Returns the number of codes in the stream */
static __attribute__((noinline)) uint32_t hc_bytes(hc_f *restrict v, const uint8_t *mp, uint32_t cnt, uint32_t fill, float c, float s, uint8_t *restrict cq) {
    const uint8_t *p = mp + ((cnt + 7) >> 3), *const p0 = p;
    const float c3 = (1.0f + c) - 1.0f;
    uint32_t b = 0, k = 0;
    fill = (uint8_t)fill;
    for (; k < cnt; k += 4) {
        uint32_t q0 = fill, q1 = fill, q2 = fill, q3 = fill;
        if (!(k & 4)) b = *mp++;
        if (!(b & 1)) q0 = *p++;
        if (!(b & 2)) q1 = *p++;
        if (!(b & 4)) q2 = *p++;
        if (!(b & 8)) q3 = *p++;
        b >>= 4;
        cq[0] = (uint8_t)q0; cq[1] = (uint8_t)q1; cq[2] = (uint8_t)q2; cq[3] = (uint8_t)q3; cq += 4;
        v[0] = c + (float)(int32_t)q0 * s; v[1] = c + (float)(int32_t)q1 * s; v[2] = c + (float)(int32_t)q2 * s; v[3] = c3 + (float)(int32_t)q3 * s; v += 4;
    }
    return (uint32_t)(p - p0);
}
/* any other width m (1..16): off + (q + 0.5) f3.  all: the codes with the padding's.  ~0: not here */
static __attribute__((noinline)) uint32_t hc_codes(hc_f *restrict v, const uint8_t *mp, uint32_t cnt, uint32_t all, uint32_t m, uint32_t fill, float off, float f3) {
    const uint8_t *p = mp + ((all + 7) >> 3);
    const uint32_t mask = (1u << m) - 1, over = m == 8 || m == 16 ? 0 : fill & ~mask;
    const float fv = off + (0.5f + (float)(int32_t)(fill & mask)) * f3;
    uint32_t coded = 0, acc = 0, b = 0;
    int32_t nb = 0, left = (int32_t)cnt;
    for (uint32_t k = 0; k < all; k++, b >>= 1) {
        float x = fv;
        if (!(k & 7)) { b = *mp++; if (b && over) return ~0u; }           /* its upper bits would go into the next codes */
        if (!(b & 1)) {
            coded++;
            while (nb < (int32_t)m) { acc |= (uint32_t)*p++ << nb; nb += 8; }
            x = off + (0.5f + (float)(int32_t)(acc & mask)) * f3;
            acc >>= m; nb -= (int32_t)m;
        }
        if (--left >= 0) *v++ = x;
    }
    return coded;
}
uint32_t __wrap_func_0053FA20(uint32_t a0, uint32_t a1) {   /* argmask: 2 0 0 - */
    const uint32_t nt = S32(a0), n = S32(a0 + 4), raw = S32(a0 + 8) & 0xFF, wid = S32(a0 + 8) >> 8 & 0xFF, cnt = n - raw;
    const hc_f *of = (const hc_f *)(uintptr_t)S32(a0 + 0xC), *sc = (const hc_f *)(uintptr_t)S32(a0 + 0x10);
    const uint8_t *w = (const uint8_t *)(uintptr_t)S32(a0 + 0x14);
    uint32_t src = S32(a0 + 0x18), out = a1, t;
    hc_f va[64] __attribute__((aligned(32))), vb[64] __attribute__((aligned(32)));
    uint8_t cq[64];
    float vc7 = 0.0f, vs7 = 0.0f, vc = 0.0f, vs = 0.0f;                      /* for the VU0 registers */
    uint32_t set = 0, last = 0;
    if ((n != 8 && n != 16 && n != 32 && n != 64) || raw > n || !U8(0x008A4658u) || !U8(0x008A4660u) || !U8(0x008A4668u)) goto real;
    for (t = 0; t < nt; t++, out += 4 * n) {
        const uint32_t m = w ? *w++ : wid, left = (cnt * m + 7) >> 3;
        const float o = *of++, s = *sc++;
        float x;
        uint32_t fill, all, coded, i;
        if (m - 1 > 15 || (m == 8 && !(cnt & 3) && ((out | 4 * raw) & 15))) goto real;
        if ((src & 0xFFF) < 0xFE0) __builtin_prefetch((const void *)(uintptr_t)(src + 32));   /* (not into the next page: it may be none) */
        x = ((float)(int32_t)(1u << m) * -o) / s;                       /* the code of zero */
        { union { float f; uint32_t u; } y = { x }; if ((y.u & 0x7F800000u) == 0x7F800000u) goto real; }
        fill = 2147483648.0f <= x ? (uint32_t)(int32_t)(x - 2147483648.0f) | 0x80000000u : (uint32_t)(int32_t)x;
        if (fill == 1u << m) fill--;
        all = m == 8 ? cnt : (left << 3) / m;
        for (i = 0; i < raw; i++) {
            const uint8_t *const q = (const uint8_t *)(uintptr_t)(src + 4 * i);
            const uint32_t u = q[0] | q[1] << 8 | q[2] << 16 | (uint32_t)q[3] << 24;
            if ((u & 0x7F800000u) > 0x70000000u) goto real;                  /* no number to calculate with */
            memcpy(&va[i], &u, 4);
        }
        {
            const uint8_t *const mp = (const uint8_t *)(uintptr_t)(src + 4 * raw);
            const float f3 = HC_FS(0x00819390u + 4 * m) * s;
            if (m == 8 && !(cnt & 3)) {
                vc7 = 0.5f * f3 + o; vs7 = f3; set = 1;
                if (cnt) { vc = vc7; vs = vs7; last = cnt; }
                coded = hc_bytes(va + raw, mp, cnt, fill, vc7, f3, cq);
            } else if ((coded = hc_codes(va + raw, mp, cnt, all, m, fill, o, f3)) == ~0u) goto real;
        }
        src += (coded * m + 32 * raw + all + 7) >> 3;
        {
            hc_f *const d = (hc_f *)(uintptr_t)out, *lo = vb, *hi = va + 8;
            uint32_t k = 8;
            if (!(out & 31)) for (i = 0; i < n; i += 8) HC_LINE(d + i);
            if (n == 8) { hc_first(d, va); continue; }          /* all the game has */
            hc_first(vb, va);
            hc_f vc[64] __attribute__((aligned(32)));
            for (; 2 * k < n; k *= 2) { hc_f *const nx = lo == vb ? vc : vb; hc_level(nx, lo, hi, k); lo = nx; hi = va + 2 * k; }
            hc_level(d, lo, hi, k);
        }
    }
    if (set) {                                                  /* vf7 c, vf10 s: the last track's; vf8 q, vf9, ACC, vf11: the last one's that had codes */
        for (int r = 7; r <= 10; r += 3) {
            union { float f; int32_t i; } y = { r == 7 ? vc7 : vs7 };
            int32_t *const f = (int32_t *)(void *)dc_vu0_vf[r];
            f[0] = y.i; f[1] = y.i >> 31; f[2] = 0; f[3] = 0;
        }
        if (last) for (int l = 0; l < 4; l++) {
            const uint32_t q = cq[last - 4 + l];
            const float c = l == 3 ? (1.0f + vc) - 1.0f : vc, y = (float)(int32_t)q;
            memcpy(&dc_vu0_vf[8][l], &q, 4);
            dc_vu0_acc[l] = c; dc_vu0_vf[9][l] = y; dc_vu0_vf[11][l] = c + y * vs;
        }
    }
    return 0;
real:
    return __real_func_0053FA20(a0, a1);
}

uint32_t func_0053FD00(HC_ARGS);
uint32_t __real_func_0053FE40(HC_ARGS);
uint32_t __real_func_00540010(HC_ARGS);
static uint32_t hc_tag;        /* the "cache object" */

/* the decoded block of frame a1 (a2 = all tracks), 0 = not kept */
static __attribute__((noinline)) uint32_t hc_block(uint32_t a0, uint32_t a1, uint32_t a2) {
    const uint32_t bs = S32(a0 + 0x24), data = S32(a0 + 0x54), size = a2 * bs * 4;
    if (!bs || (bs & (bs - 1)) || !size || a2 > HC_ARENA / 4 / bs || data - S32(BLK_BASE) >= S32(BLK_SIZE)) return 0;
    const uint32_t block = a1 / bs, src = data + S32(a0 + 0x4C) + S32(data + S32(a0 + 0x44) + 4 * block);
    hc_e *e;
    for (e = hc_tab; e < hc_tab + HC_N; e++)
        if (e->size == size && e->data == data && e->block == block) {
            const uint32_t kd = hc_key(e->key, a0, a2);
            if (hc_src(e->src, src) | kd) { e->size = 0; continue; }
            if (e->vu) { memcpy(dc_vu0_vf[7], e->vf[0], 5 * 16); memcpy(dc_vu0_acc, e->vf[5], 16); }
            return (uint32_t)(uintptr_t)(hc_mem + e->off);
        }
    const uint32_t room = (size + 31u) & ~31u;
    if (hc_pos + room > HC_ARENA) hc_pos = 0;
    for (e = hc_tab; e < hc_tab + HC_N; e++)   /* blocks under the new one go */
        if (e->size && e->off < hc_pos + room && hc_pos < e->off + e->size) e->size = 0;
    e = &hc_tab[hc_next++ % HC_N];
    e->size = 0; e->off = hc_pos; hc_pos += room;
    const uint32_t buf = (uint32_t)(uintptr_t)(hc_mem + e->off);
    /* the 8-bit path loads vf7 with a sign-extended word: {0, 1} still there after the decode = never taken */
    uint32_t w0[2];
    memcpy(w0, dc_vu0_vf[7], 8);
    const uint32_t mark[2] = { 0, 1 };
    memcpy(dc_vu0_vf[7], mark, 8);
    func_0053FD00(a0, a1, buf, a2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    e->vu = memcmp(dc_vu0_vf[7], mark, 8) != 0;
    if (!e->vu) memcpy(dc_vu0_vf[7], w0, 8);
    e->data = data; e->block = block;
    hc_key(e->key, a0, a2); hc_src(e->src, src);
    memcpy(e->vf[0], dc_vu0_vf[7], 5 * 16); memcpy(e->vf[5], dc_vu0_acc, 16);
    e->size = size; hc_span(data);
    return buf;
}
uint32_t __wrap_func_0053FE40(HC_ARGS) {
    if (S32(a3) != (uint32_t)(uintptr_t)&hc_tag) return __real_func_0053FE40(a0, a1, a2, a3, HC_REST);
    return hc_block(a0, a1, a2);
}

#define HC_F(a) (*(hc_f *)(uintptr_t)(a))
/* func_00540010 for two frames of one kept block; 0 = not done. Tracks: u16 masks at anim+0x54 + +0x3C, bits 0-1 / 2-3 /
 * 4-5 = 2: no translation / rotation / scale; else one bit a component from bit 6 on: sampled (1) or the next constant of
 * anim+0x54 + +0x40. A constant rotation w of +-2 stands for the root of what x, y, z leave. */
uint32_t func_0053F600(uint32_t);
static int hc_sample(uint32_t an, uint32_t want, uint32_t out, float time) {
    const uint32_t mon = S32(0x00872F68u), bs = S32(an + 0x24), data = S32(an + 0x54);
    const int32_t a = (int32_t)S32(an + 0x20) - 1;   /* frames: func_0053F600, the vtable's +0x1C */
    const float dur = HC_F(an + 0xC);
    const uint32_t fr = S32(S32(an) + 0x1C);   /* the vtable word: patched to the linked function at build time, or the PS2 address */
    if (S32(mon + 4) < S32(mon + 0xC) || (fr != (uint32_t)(uintptr_t)&func_0053F600 && fr != 0x0053F600u) || a < 0 || dur == 0.0f) return 0;
    const float x = (float)a * (time / dur);
    if (!(x < 2147483648.0f) || !(x > -2147483648.0f)) return 0;
    uint32_t i = (uint32_t)(int32_t)x;
    float f1 = 1.0f;
    if ((uint32_t)a - 1u < i) i = (uint32_t)a - 1u; else f1 = x - (float)(int32_t)i;
    if (!bs || (bs & (bs - 1)) || (i & (bs - 1)) == bs - 1) return 0;
    const uint32_t blk = hc_block(an, i, S32(an + 0x2C));
    if (!blk) return 0;
    const float f0 = 1.0f - f1;
    const hc_f *b = (const hc_f *)(uintptr_t)(blk + 4 * (i & (bs - 1))), *k = (const hc_f *)(uintptr_t)(data + S32(an + 0x40));
    const uint16_t *mask = (const uint16_t *)(uintptr_t)(data + S32(an + 0x3C));
    hc_f *o = (hc_f *)(uintptr_t)out;
#define HC_C(bit, d) { if (m & (bit)) { d = f0 * b[0] + f1 * b[1]; b += bs; } else d = *k++; }
    for (uint32_t t = 0; t < want; t++, o += 12) {
        const uint32_t m = *mask++;
        float c;
        if ((m & 3) != 2) { HC_C(0x100, c) o[0] = c; HC_C(0x80, c) o[1] = c; HC_C(0x40, c) o[2] = c; }
        else { o[0] = 0.0f; o[1] = 0.0f; o[2] = 0.0f; o[3] = 0.0f; }
        if ((m & 0xC) != 8) {
            float qx, qy, qz, qw;
            HC_C(0x1000, qx) HC_C(0x800, qy) HC_C(0x400, qz) HC_C(0x200, qw)
            if (__builtin_fabsf(qw) == 2.0f) {
                float l = (qx * qx + qy * qy) + qz * qz;
                if (!(l <= 1.0f)) l = 1.0f;
                l = __builtin_sqrtf(1.0f - l);
                qw = qw <= 0.0f ? -l : l;
            }
            o[4] = qx; o[5] = qy; o[6] = qz; o[7] = qw;
        } else { o[4] = 0.0f; o[5] = 0.0f; o[6] = 0.0f; o[7] = 1.0f; }
        if ((m & 0x30) != 0x20) { HC_C(0x8000, c) o[8] = c; HC_C(0x4000, c) o[9] = c; HC_C(0x2000, c) o[10] = c; }
        else { o[8] = 1.0f; o[9] = 1.0f; o[10] = 1.0f; o[11] = 1.0f; }
    }
#undef HC_C
    return 1;
}
uint32_t __wrap_func_00540010(HC_ARGS) {
    if (!a3 && hc_sample(a0, a1, a2, f12)) return 0;   /* sampleTracks: void, v0 is a leftover in the original */
    return __real_func_00540010(a0, a1, a2, a3 ? a3 : (uint32_t)(uintptr_t)&hc_tag, HC_REST);
}
