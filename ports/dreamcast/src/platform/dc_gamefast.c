/* Native, exact replacements of small hot game functions (ld --wrap, Makefile GAME_WRAPS). Every function here
 * returns what the translated original returns for every input and writes the same memory; host-checked against the
 * translated original (tests/asm_c/test_gamefast.sh: bin2asm + mips2c of the original, or the decomp source).
 * Plain C, no KOS headers: the host test compiles this file as is.
 *
 * func_001FF820: std::map<Key, ...> comparator, Key = two std::bitset<128> (32 bytes at node + 0x10; callers
 *   func_001FF760 lower_bound, func_00200220). Original: if the first bitsets are equal (func_001E8710: 2 x u64) the
 *   second decide; then bit by bit from bit 0 (func_001FF930 size() = 128, func_001FF940 = test(i) with a range check
 *   that cannot fire for i < 128, func_002003A0 the bit read) until a and b differ; result = a's bit there, 0 when
 *   all equal. Native: xor per 32-bit word, the lowest set bit of the first non-zero xor is the first differing bit
 *   (EE and SH-4 little-endian: bit i of the u64 at 8 * (i >> 6) = bit i & 31 of the u32 at 4 * (i >> 5)).
 *   b57 DR PROF: 1FF820 + 1FF940 + 2003A0 = 706 samples, 5.4 ms/frame (1FF940 has no other caller).
 * func_0028A8B0: CSD vertex colour tint (decomp src/gameplay/t92_func_0028A8B0.cpp): 4 * n88 colours (vertex stride
 *   20 when f94 else 12, colour at +8) = per byte c * k / 255, k = tint at +0x24. Exact integer form of p / 255 for
 *   p = c * k in [0, 65025]: (p + 1 + (p >> 8)) >> 8, two bytes per 32-bit word (16-bit lanes, <= 65280: no carry);
 *   k = 0xFFFFFFFF (c * 255 / 255 = c): a plain colour copy. */
#include <stdint.h>

#define GF_U32(a) (*(const uint32_t *)(uintptr_t)(a))

uint32_t __wrap_func_001FF820(uint32_t self, uint32_t pa, uint32_t pb) {
    const uint32_t *a = (const uint32_t *)(uintptr_t)pa, *b = (const uint32_t *)(uintptr_t)pb;
    uint32_t x0 = a[0] ^ b[0], x1 = a[1] ^ b[1], x2 = a[2] ^ b[2], x3 = a[3] ^ b[3];
    (void)self;
    if (!(x0 | x1 | x2 | x3)) {   /* first bitsets equal: the second decide */
        a += 4; b += 4;
        x0 = a[0] ^ b[0]; x1 = a[1] ^ b[1]; x2 = a[2] ^ b[2]; x3 = a[3] ^ b[3];
    }
    if (x0) return (a[0] & (x0 & -x0)) != 0;
    if (x1) return (a[1] & (x1 & -x1)) != 0;
    if (x2) return (a[2] & (x2 & -x2)) != 0;
    if (x3) return (a[3] & (x3 & -x3)) != 0;
    return 0;
}

static inline uint32_t gf_tint(uint32_t c, uint32_t k) {
    uint32_t rb = (c & 0xFFu) * (k & 0xFFu) | ((c >> 16 & 0xFFu) * (k >> 16 & 0xFFu)) << 16;
    uint32_t ga = (c >> 8 & 0xFFu) * (k >> 8 & 0xFFu) | ((c >> 24) * (k >> 24)) << 16;
    rb = (rb + 0x00010001u + (rb >> 8 & 0x00FF00FFu)) >> 8 & 0x00FF00FFu;
    ga = (ga + 0x00010001u + (ga >> 8 & 0x00FF00FFu)) >> 8 & 0x00FF00FFu;
    return rb | ga << 8;
}

void __wrap_func_0028A8B0(uint32_t self) {
    uint32_t k = GF_U32(self + 0x24), st = GF_U32(self + 0x94) ? 20u : 12u;
    uintptr_t s = GF_U32(self + 0x8C) + 8u, d = GF_U32(self + 0x90) + 8u;
    for (int32_t i = 0; i < (int32_t)GF_U32(self + 0x88); i++) {   /* n88 re-read per quad, as the original */
        if (k == 0xFFFFFFFFu) {
            for (int j = 0; j < 4; j++, s += st, d += st) *(uint32_t *)d = *(const uint32_t *)s;
        } else {
            for (int j = 0; j < 4; j++, s += st, d += st) *(uint32_t *)d = gf_tint(*(const uint32_t *)s, k);
        }
    }
}

/* func_000E48A0: the task-tree walk (TObject: flags u16 +4, sibling +0xC, first child +0x14, pause bits u16 +0x1A,
 *   vptr +0x1C; MW vtable slots at +0x08 deleting dtor (this, 1), +0x10 start (this, dt), +0x14 update (this, dt),
 *   +0x1C "may update" (this) -> bool; decomp asm fallback src/asm/asm_func_000E48A0.cpp). Per child, sibling read
 *   first: not started (flags & 0x80 clear) -> start, flags |= 0x80; then flags & 0x1F == 0: unless paused
 *   (main task u16 +0x20 & child +0x1A), may-update ? update; recurse unless flags & 0x8000. flags & 0x10: destroy
 *   unless & 0x20. flags & 1 (not & 0x20): flags |= 0x10. flags & 2: flags &= ~2, destroy every child, then the
 *   may-update / update pair; no recursion. The depth word gp-0x5290 counts nested walks. First call ever (main task
 *   word gp-0x5298 still 0: TMainTask_Construct + atexit registration): the translated original.
 *   The virtual calls take the translated computed-call path at the same sites with the same register values as the
 *   translation (a1 = the caller's until the first destroy call sets it to 1, a2-t3 / f13-f19 the caller's, f12 dt;
 *   site 0 resolves wide with a1's upper half, the others plain; stack-argument pointer published); returns the last
 *   call's v0 (0 without one), as the translation. b57 DR PROF: 1.09 ms/frame self in the translation. */
typedef struct { volatile uint32_t key; void *volatile fn; } gf_ic_t;   /* = mips2c's dc_ic_t (wide_ind.c) */
void *dc_ic_miss(gf_ic_t *ic, uint32_t addr);
void *dc_ic_miss_w(gf_ic_t *ic, uint32_t addr, uint32_t h1, uint32_t h2, uint32_t h3);
extern volatile uint32_t dc_mips_argsp;
typedef uint32_t (*gf_fn)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                          float, float, float, float, float, float, float, float);
static inline __attribute__((always_inline)) gf_fn gf_ic(gf_ic_t *ic, uint32_t a) {
    uint32_t k1 = ic->key; void *f = ic->fn; uint32_t k2 = ic->key;
    return (gf_fn)(__builtin_expect(k1 == a && k2 == a && a != 0, 1) ? f : dc_ic_miss(ic, a));
}
static inline __attribute__((always_inline)) gf_fn gf_ic_w(gf_ic_t *ic, uint32_t a, uint32_t h1) {
    uint32_t k1 = ic->key; void *f = ic->fn; uint32_t k2 = ic->key;
    return (gf_fn)(__builtin_expect(k1 == a && k2 == a && a != 0, 1) ? f : dc_ic_miss_w(ic, a, h1, 0u, 0u));
}
#define GF_W32(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define GF_W16(a) (*(volatile uint16_t *)(uintptr_t)(a))
#define GF_VT(o, s) GF_W32(GF_W32((o) + 0x1C) + (s))   /* vtable slot word */
#define TASK_MAIN  0x00872CD8u   /* gp-0x5298 */
#define TASK_DEPTH 0x00872CE0u   /* gp-0x5290 */
#define GF_ARGS uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2, uint32_t t3, \
    float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19
#define GF_REST a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19
uint32_t __real_func_000E48A0(GF_ARGS);
#ifndef DC_WATCH_ADDR   /* WATCH= builds wrap the original walker with the tree check instead (dc_watchsw.c) */
static gf_ic_t gf_ic_task[7];
uint32_t __wrap_func_000E48A0(GF_ARGS) {
    if (!GF_W32(TASK_MAIN)) return __real_func_000E48A0(a0, a1, GF_REST);
    uint32_t frame[2] = { 0, 0 }, v0 = 0;
    const uint32_t ap = (uint32_t)(uintptr_t)frame, main = GF_W32(TASK_MAIN), d = GF_W32(TASK_DEPTH);
    const uint32_t s0 = GF_W16(main + 0x20);
    GF_W32(TASK_DEPTH) = d + 1;
    for (uint32_t s1, s2 = GF_W32(a0 + 0x14); s2;) {
        s1 = s2;
        uint32_t fl = GF_W16(s1 + 4);
        s2 = GF_W32(s1 + 0xC);
        if (!(fl & 0x80)) {
            const uint32_t jt = GF_VT(s1, 0x10);
            dc_mips_argsp = ap; v0 = gf_ic_w(&gf_ic_task[0], jt, (uint32_t)((int32_t)a1 >> 31))(s1, a1, GF_REST);
            GF_W16(s1 + 4) = (uint16_t)(GF_W16(s1 + 4) | 0x80);
        }
        fl = GF_W16(s1 + 4);
        if (fl & 0x1F) {
            if (fl & 0x10) {
                if (!(fl & 0x20) && s1) {
                    const uint32_t jt = GF_VT(s1, 0x08);
                    a1 = 1; dc_mips_argsp = ap; v0 = gf_ic(&gf_ic_task[1], jt)(s1, a1, GF_REST);
                }
                continue;
            }
            if ((fl & 1) && !(fl & 0x20)) { GF_W16(s1 + 4) = (uint16_t)(fl | 0x10); continue; }
            if (fl & 2) {
                GF_W16(s1 + 4) = (uint16_t)(GF_W16(s1 + 4) & 0xFFFD);
                for (uint32_t c; (c = GF_W32(s1 + 0x14)) != 0;) {
                    const uint32_t jt = GF_VT(c, 0x08);
                    a1 = 1; dc_mips_argsp = ap; v0 = gf_ic(&gf_ic_task[2], jt)(c, a1, GF_REST);
                }
                if (!s0 || !(GF_W16(s1 + 0x1A) & s0)) {
                    uint32_t jt = GF_VT(s1, 0x1C);
                    dc_mips_argsp = ap; v0 = gf_ic(&gf_ic_task[3], jt)(s1, a1, GF_REST);
                    if (v0) { jt = GF_VT(s1, 0x14); dc_mips_argsp = ap; v0 = gf_ic(&gf_ic_task[4], jt)(s1, a1, GF_REST); }
                }
            }
            continue;
        }
        if (!s0 || !(GF_W16(s1 + 0x1A) & s0)) {
            uint32_t jt = GF_VT(s1, 0x1C);
            dc_mips_argsp = ap; v0 = gf_ic(&gf_ic_task[5], jt)(s1, a1, GF_REST);
            if (v0) { jt = GF_VT(s1, 0x14); dc_mips_argsp = ap; v0 = gf_ic(&gf_ic_task[6], jt)(s1, a1, GF_REST); }
        }
        if (!(GF_W16(s1 + 4) & 0x8000)) v0 = __wrap_func_000E48A0(s1, a1, GF_REST);
    }
    GF_W32(TASK_DEPTH) = GF_W32(TASK_DEPTH) - 1;
    return v0;
}
#endif

/* func_001FF1D0 (a, b): KeyTable pair test (decomp src/gameplay/s174_func_001FF1D0.cpp): table = *gp-0x4FE0
 *   {?, n, entries}, entry 32 B = two bitset<128>; func_001FF6F0 indexes with a range check (i >= n: fprintf + abort),
 *   then (entry[b].first & entry[a].second).any() (func_001FF5E0 AND, func_001FF6B0 any). Native: 4 word ANDs; an
 *   index out of range runs the original (its error path).
 * func_001EF830 (self, a, b): pair filter on top of it (decomp t02_func_001EF830.cpp): 0 if a or b is 1, else
 *   test(a, b) || test(b, a). b57 DR PROF: 1EF830 + 1FF1D0 + 1FF6F0 = 0.6 ms/frame. */
#define KT_TABLE 0x00872F90u
uint32_t __real_func_001FF1D0(uint32_t a, uint32_t b);
uint32_t __wrap_func_001FF1D0(uint32_t a, uint32_t b) {
    const uint32_t t = GF_U32(KT_TABLE), n = GF_U32(t + 4), d = GF_U32(t + 8);
    if (a >= n || b >= n) return __real_func_001FF1D0(a, b);
    const uint32_t *p = (const uint32_t *)(uintptr_t)(d + (a << 5)) + 4, *q = (const uint32_t *)(uintptr_t)(d + (b << 5));
    return ((p[0] & q[0]) | (p[1] & q[1]) | (p[2] & q[2]) | (p[3] & q[3])) != 0;
}
uint32_t __wrap_func_001EF830(uint32_t self, uint32_t a, uint32_t b) {
    (void)self;
    if (a == 1 || b == 1) return 0;
    if (__wrap_func_001FF1D0(a, b)) return 1;
    return __wrap_func_001FF1D0(b, a);
}

/* Broadphase sweep-and-prune endpoint lists (bin2asm; caller func_0060D270): a list is {data, s32 n, cap (low 30
 * bits)} of n {u16 key, u16 id} entries, sorted by key between sentinels.
 * func_0060C890 (list, -, id, lo, hi, &lo_index, &hi_index): n += 2 (grow first through func_005483E0 (list,
 *   max(2 cap, n + 2), 4) when cap < n + 2); from the old last entry down, entries with key >= hi move up 2 slots, hi
 *   goes in (&hi_index = its index + 1 below); then entries below it with key > lo move up 1 slot, lo goes in;
 *   &hi_index = slot + 2, &lo_index = slot + 1 (slot = signed byte offset / 4). Returns the grow call's v0, else 0.
 * func_0060CB60 (-, records, count, bounds): per 16-byte record, each of its 6 u16 endpoint indices += the number of
 *   the two matching insert positions (bounds[i] - 1 or - 2) below it (32-bit difference sign bits). Returns 0.
 * Both as the translation: same loads / stores in the same order. b57 DR PROF: 0.63 + 0.35 ms/frame. */
uint32_t func_005483E0(GF_ARGS);
uint32_t __wrap_func_0060C890(GF_ARGS) {
    uint32_t v0 = 0;
    const uint32_t cap = GF_W32(a0 + 8) & 0x3FFFFFFFu;
    const int32_t n2 = (int32_t)GF_W32(a0 + 4) + 2;
    if ((int32_t)cap < n2) {
        int32_t nc = (int32_t)(cap << 1);
        if (!(n2 < nc)) nc = n2;
        v0 = func_005483E0(a0, (uint32_t)nc, 4, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
    }
    GF_W32(a0 + 4) = (uint32_t)n2;
    uint32_t p = GF_W32(a0) + ((uint32_t)(n2 - 3) << 2);
    const uint32_t hi = t0 & 0xFFFF, lo = a3 & 0xFFFF;
    if (!(GF_W16(p) < hi))
        do { GF_W16(p + 8) = GF_W16(p); GF_W16(p + 10) = GF_W16(p + 2); p -= 4; } while (!(GF_W16(p) < hi));
    GF_W16(p + 10) = (uint16_t)a2; GF_W16(p + 8) = (uint16_t)t0;
    GF_W16(t2) = (uint16_t)((int32_t)(p - GF_W32(a0)) / 4 + 2);
    if (lo < GF_W16(p))
        do { GF_W16(p + 4) = GF_W16(p); GF_W16(p + 6) = GF_W16(p + 2); p -= 4; } while (lo < GF_W16(p));
    GF_W16(p + 4) = (uint16_t)a3; GF_W16(p + 6) = (uint16_t)a2;
    GF_W16(t1) = (uint16_t)((int32_t)(p - GF_W32(a0)) / 4 + 1);
    return v0;
}
#define GF_ADJ(o, A, B) do { const uint32_t f_ = GF_W16(r + (o)); \
    GF_W16(r + (o)) = (uint16_t)(f_ + (((A) - f_) >> 31) + (((B) - f_) >> 31)); } while (0)
uint32_t __wrap_func_0060CB60(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    const uint32_t x0 = (GF_W16(a3) - 1u) & 0xFFFF, y1 = (GF_W16(a3 + 2) - 1u) & 0xFFFF, x2 = (GF_W16(a3 + 4) - 2u) & 0xFFFF,
                   y3 = (GF_W16(a3 + 6) - 2u) & 0xFFFF, z4 = (GF_W16(a3 + 8) - 1u) & 0xFFFF, z5 = (GF_W16(a3 + 10) - 2u) & 0xFFFF;
    const uint32_t end = a1 + (a2 << 4);
    (void)a0;
    for (uint32_t r = a1; r < end; r += 16) {
        GF_ADJ(8, z4, z5); GF_ADJ(0, x0, x2); GF_ADJ(10, z4, z5); GF_ADJ(4, x0, x2); GF_ADJ(2, y1, y3); GF_ADJ(6, y1, y3);
    }
    return 0;
}
