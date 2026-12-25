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
extern float dc_vu0_vf[32][4], dc_vu0_acc[4];

void dc_hkachunk_freed(uint32_t lo, uint32_t hi) {
    uint32_t n = 0;
    for (hc_e *e = hc_tab; e < hc_tab + HC_N; e++) {
        if (e->size && e->data >= lo && e->data < hi) e->size = 0;
        n += e->size != 0;
    }
    dc_hkachunk_live = n;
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
    e->size = size; dc_hkachunk_live = 1;
    return buf;
}
uint32_t __wrap_func_0053FE40(HC_ARGS) {
    if (S32(a3) != (uint32_t)(uintptr_t)&hc_tag) return __real_func_0053FE40(a0, a1, a2, a3, HC_REST);
    return hc_block(a0, a1, a2);
}

typedef float __attribute__((may_alias)) hc_f;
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
