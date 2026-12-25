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
 *   k = 0xFFFFFFFF (c * 255 / 255 = c): a plain colour copy. A quad's four colours in one block (unrolled; loads and
 *   stores in the same order, in-place quads included): tex-b57 DR PROF 0.44 ms/frame, half of it at the 4-step loop. */
#include <stdint.h>
#include <string.h>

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
#pragma GCC unroll 4
            for (int j = 0; j < 4; j++, s += st, d += st) *(uint32_t *)d = *(const uint32_t *)s;
        } else {
#pragma GCC unroll 4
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
 *   call's v0 (0 without one), as the translation. b57 DR PROF: 1.09 ms/frame self in the translation.
 *   tex-b57 DR PROF: 1.13 ms/frame self in this native, ~1/3 of it the entry / exit of walks into childless tasks. */
typedef struct { volatile uint32_t key; void *volatile fn; } gf_ic_t;   /* = mips2c's dc_ic_t (wide_ind.c) */
void *dc_ic_miss(gf_ic_t *ic, uint32_t addr);
void *dc_ic_miss_w(gf_ic_t *ic, uint32_t addr, uint32_t h1, uint32_t h2, uint32_t h3);
extern float dc_vu0_vf[32][4], dc_vu0_acc[4];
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
/* The walk's virtual sites are megamorphic (every task class has its own targets): a single-entry inline cache missed
 * almost every call and refilled under irq_disable (dc_ic_fill). Sites 1-6 probe the resolve memo inline instead
 * (dc_resolve_memo.h, the answer mips_resolve memoises: same target); site 0 (start, wide a1) calls mips_resolve_w,
 * whose wide memo serves it (P3(d), build-plan/nonrender_plan_b94.md #7). */
typedef struct { volatile uint32_t key; void *volatile fn; } gf_rmemo_t;   /* = dc_rmemo_t */
extern gf_rmemo_t dc_rmemo[];   /* RMEMO_SETS 512 x 2 ways (dc_resolve_memo.h) */
void *mips_resolve(uint32_t);
void *mips_resolve_w(uint32_t, uint32_t, uint32_t, uint32_t);
static inline __attribute__((always_inline)) gf_fn gf_rm(uint32_t a) {
    gf_rmemo_t *e = &dc_rmemo[2u * (((a >> 2) ^ (a >> 11)) & 511u)];
    uint32_t k1 = e[0].key; void *f = e[0].fn; uint32_t k2 = e[0].key;
    if (__builtin_expect(k1 == a && k2 == a && a != 0, 1)) return (gf_fn)f;
    k1 = e[1].key; f = e[1].fn; k2 = e[1].key;
    if (k1 == a && k2 == a && a != 0) return (gf_fn)f;
    return (gf_fn)mips_resolve(a);
}
/* A code pointer read from game data (vtable slot, callback word) is the linked address of its function: tools/make_psdata.py
 * --fnptr writes it at build time (--wrap resolved, as in these references). The PS2 address stays only in words of functions
 * outside the link's list. */
#define GF_IS(word, fn, ps2) ((word) == (uint32_t)(uintptr_t)(fn) || (word) == (ps2))
extern uint32_t func_001F7B00(GF_ARGS), func_000D51A0(GF_ARGS), func_001F3360(GF_ARGS);
/* "may update" answered in place for the two functions nearly every task has there (~500 calls an update, 16 arguments
 * each): func_000D51A0 = 1, and func_001F7B00 (below) while the task's switch state stays as it is (enable byte +0xB4
 * clear: 1; else previous = current = (an input byte is 1)). 0: not answered, nothing written. */
static inline __attribute__((always_inline)) int gf_may_update(uint32_t s1, uint32_t jt, uint32_t *v0) {
#define SW8(a) (*(volatile int8_t *)(uintptr_t)(a))
    if (GF_IS(jt, func_001F7B00, 0x001F7B00u)) {
        if (SW8(s1 + 0xB4)) {
            const int8_t cur = SW8(s1 + 0xB5);
            const int8_t in = *(volatile uint8_t *)(uintptr_t)GF_W32(s1 + 0xAC) == 1 || *(volatile uint8_t *)(uintptr_t)GF_W32(s1 + 0xB0) == 1;
            if (in != cur) return 0;
            SW8(s1 + 0xB6) = cur;
            *v0 = cur != 0;
        } else *v0 = 1;
        return 1;
    }
    if (GF_IS(jt, func_000D51A0, 0x000D51A0u)) { *v0 = 1; return 1; }
    return 0;
}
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
        /* the next task's two lines (links / flags, switch state) come in while this one runs: ~790 tasks an update, a
         * miss on each was a third of the walk (pref: no exception, no effect on an unmapped address) */
        __builtin_prefetch((const void *)(uintptr_t)s2);
        if (!(fl & 0x80)) {
            const uint32_t jt = GF_VT(s1, 0x10);
            dc_mips_argsp = ap; v0 = ((gf_fn)mips_resolve_w(jt, (uint32_t)((int32_t)a1 >> 31), 0u, 0u))(s1, a1, GF_REST);
            GF_W16(s1 + 4) = (uint16_t)(GF_W16(s1 + 4) | 0x80);
        }
        fl = GF_W16(s1 + 4);
        if (fl & 0x1F) {
            if (fl & 0x10) {
                if (!(fl & 0x20) && s1) {
                    const uint32_t jt = GF_VT(s1, 0x08);
                    a1 = 1; dc_mips_argsp = ap; v0 = gf_rm(jt)(s1, a1, GF_REST);
                }
                continue;
            }
            if ((fl & 1) && !(fl & 0x20)) { GF_W16(s1 + 4) = (uint16_t)(fl | 0x10); continue; }
            if (fl & 2) {
                GF_W16(s1 + 4) = (uint16_t)(GF_W16(s1 + 4) & 0xFFFD);
                for (uint32_t c; (c = GF_W32(s1 + 0x14)) != 0;) {
                    const uint32_t jt = GF_VT(c, 0x08);
                    a1 = 1; dc_mips_argsp = ap; v0 = gf_rm(jt)(c, a1, GF_REST);
                }
                if (!s0 || !(GF_W16(s1 + 0x1A) & s0)) {
                    uint32_t jt = GF_VT(s1, 0x1C);
                    dc_mips_argsp = ap; v0 = gf_rm(jt)(s1, a1, GF_REST);
                    if (v0) { jt = GF_VT(s1, 0x14); dc_mips_argsp = ap; v0 = gf_rm(jt)(s1, a1, GF_REST); }
                }
            }
            continue;
        }
        if (!s0 || !(GF_W16(s1 + 0x1A) & s0)) {
            uint32_t jt = GF_VT(s1, 0x1C);
            __builtin_prefetch((const void *)(uintptr_t)(s2 + 0xB4));
            if (!gf_may_update(s1, jt, &v0)) { dc_mips_argsp = ap; v0 = gf_rm(jt)(s1, a1, GF_REST); }
            if (v0) { jt = GF_VT(s1, 0x14); dc_mips_argsp = ap; v0 = gf_rm(jt)(s1, a1, GF_REST); }
        }
        /* recursion into a childless task (main task set): its walk only bumps and restores the depth word, no call,
         * v0 0; done inline (same final memory, calls and v0) */
        if (!(GF_W16(s1 + 4) & 0x8000))
            v0 = (GF_W32(s1 + 0x14) || !GF_W32(TASK_MAIN)) ? __wrap_func_000E48A0(s1, a1, GF_REST) : 0;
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
    const uint32_t t = GF_U32(KT_TABLE), n = GF_U32(t + 4), d = GF_U32(t + 8);
    if (a >= n || b >= n) return __wrap_func_001FF1D0(a, b) ? 1 : __wrap_func_001FF1D0(b, a);
    /* both directions at once: an entry is one cache line, the tests are pure */
    const uint32_t *p = (const uint32_t *)(uintptr_t)(d + (a << 5)), *q = (const uint32_t *)(uintptr_t)(d + (b << 5));
    return ((p[4] & q[0]) | (p[5] & q[1]) | (p[6] & q[2]) | (p[7] & q[3]) | (q[4] & p[0]) | (q[5] & p[1]) | (q[6] & p[2]) | (q[7] & p[3])) != 0;
}
/* func_001F3260 (out, filter, a, b): the collidable filter's virtual on it: *out = pair filter (a+0x24, b+0x1C) */
uint32_t __wrap_func_001F3260(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    const uint32_t v = __wrap_func_001EF830(a1, GF_U32(a2 + 0x24), GF_U32(a3 + 0x1C));
    *(volatile uint8_t *)(uintptr_t)a0 = (uint8_t)v;
    return v;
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

/* func_0060A860 (sap, ids, bounds, count, add_vec, rem_vec): broadphase update of moved handles (bin2asm, called
 * through vtable word 0x861164). Per entry (a pointer to an object whose first word is the handle id; handle =
 * *(sap+0xA0) + id * 16; bounds record 32 B: u32 min xyz at
 * +0/4/8, max at +0x10/14/18, edge key = value >> 15, min & ~1, max | 1), for the three edge lists (sap+0xAC: handle
 * edge indices +8/+0xA, sap+0xB8: +0/+4, sap+0xC4: +2/+6) in that order: min down, max up, max down, min up
 * (insertion steps over {u16 key, u16 id} entries; key bit 0 = max edge). Passing another handle's edge moves its
 * index by one; passing its opposite edge with the other two axes overlapping (bit 15 of the index differences; the
 * first list tests the packed words +0/+4 with one 32-bit subtract each, as the original) adds the pair (min down /
 * max up) or removes it (max down / min up): list 1 through func_006091A0 / func_00609290 (*(sap+0xD8), h, id,
 * other, vec), lists 2-3 through func_006090A0 / func_00609120 (h, other, vec); the callees (translated) read only those
 * arguments. b57 DR PROF: 2.2 ms/frame. */
uint32_t func_006090A0(GF_ARGS);
uint32_t func_00609120(GF_ARGS);
uint32_t func_006091A0(GF_ARGS);
uint32_t func_00609290(GF_ARGS);
typedef uint16_t __attribute__((may_alias)) gf_u16a;
typedef uint32_t __attribute__((may_alias)) gf_u32a;
#define S16(a) (*(gf_u16a *)(uintptr_t)(a))
#define S32(a) (*(gf_u32a *)(uintptr_t)(a))
/* The insertion runs (ws-cg 2026-12-21): the final memory, the pair calls (same arguments, same order) and v0 are the
 * translation's; the stores between are fewer. An entry {u16 key, u16 id} moves as one 32-bit word (edge lists are
 * Havok arrays: allocator blocks, 4-byte aligned), the moving handle's id is stored once at its final slot (the
 * original rewrites it at every step and overwrites it at the next), and the overlap test reads the moving handle's
 * other-axis indices once per axis (an axis' runs write only that axis' two indices, of any handle). The pair calls of
 * a run are collected (up to SAP_PEND, then flushed) and made at its end, in order: the pair callees read the handles'
 * +0xC words and their own vectors, never an edge list or an index (func_006090A0 / 00609120 / 006091A0 / 00609290 and
 * the vector grow func_005484A0). Flycast's cost model (first 3 memory accesses of a block 5 cycles each with the MMU,
 * the rest their issue cycles) then charges one block a step instead of 2-3 (b196p DR: 0x6093C0 2.4 ms/frame). */
#define SAP_PEND 64u
static inline __attribute__((always_inline)) uint32_t sap_calls(const int ax, const int rem, const uint32_t a0, const uint32_t h,
                                                                const uint32_t id, const uint32_t t0, const uint32_t t1,
                                                                const uint32_t *q, const uint32_t n, uint32_t v0) {
    for (uint32_t i = 0; i < n; i++) {
        if (ax == 0) v0 = rem ? func_00609290(S32(a0 + 0xD8), h, id, q[i], t1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
                              : func_006091A0(S32(a0 + 0xD8), h, id, q[i], t0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        else v0 = rem ? func_00609120(h, q[i], t1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
                      : func_006090A0(h, q[i], t0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    }
    return v0;
}
/* the overlap test of the passed handle o against the moving one (g: its other-axis indices, read once per axis):
 * bit 15 (and for list 1 bit 31) of the differences = separated; moved to the sign bit (no mask constant to load) */
#define SAP_SEP_0(o) sap_sgn2(((g1 - S32(o)) | (S32((o) + 4) - g0)))   /* list 1: packed words, as the original */
#define SAP_SEP_1(o) ((((g0 - S16((o) + 8)) | (S16((o) + 0xA) - g1) | (g2 - S16((o) + 2)) | (S16((o) + 6) - g3))) << 16)
#define SAP_SEP_2(o) ((((g0 - S16(o)) | (S16((o) + 4) - g1) | (g2 - S16((o) + 8)) | (S16((o) + 0xA) - g3))) << 16)
static inline __attribute__((always_inline)) uint32_t sap_sgn2(const uint32_t x) { return x | (x << 16); }
/* one insertion run (NAME: axis AX, index fields MI / MA, direction DN, index update UPD of field f, pair candidate when
 * the passed key's bit 0 is ODD): moves entries past `key` while the pending array has room. A run is its own function
 * so that its dozen live values get registers. The loop test is one sign test (key passed and room left); a step is
 * the parity branch and one block of loads / stores (the overlap test only for a candidate, its pair recorded without
 * a branch). */
typedef struct { uint32_t p, w; uint32_t *qp; } sap_st;
#define SAP_STEP(DN) do { if (DN) { p -= 4; w = S32(p - 4); } else { p += 4; w = S32(p + 4); } } while (0)
#define SAP_RUN(NAME, AX, MI, MA, DN, UPD, ODD)                                                                         \
static __attribute__((noinline, optimize("no-crossjumping"))) void NAME(sap_st *st, const uint32_t key,                \
        const uint32_t hb, const uint32_t *g, uint32_t *const qe, const uint32_t base) {                               \
    const uint32_t g0 = g[0], g1 = g[1], g2 = g[2], g3 = g[3];                                                         \
    uint32_t p = st->p, w = st->w, *qp = st->qp;                                                                       \
    (void)g2; (void)g3; (void)base;                                                                                    \
    while ((int32_t)((DN ? key - (w & 0xFFFFu) : (w & 0xFFFFu) - key) & (uint32_t)(qp - qe)) < 0) {                    \
        const uint32_t o = hb + ((w >> 16) << 4);                                                                      \
        if ((w & 1u) == (ODD)) {   /* a pair candidate: the overlap test */                                            \
            const uint32_t f = o + ((ODD) ? (MA) : (MI));                                                              \
            S32(p) = w; UPD;                                                                                           \
            *qp = o; qp += (int32_t)SAP_SEP_##AX(o) >= 0;                                                              \
            SAP_STEP(DN);                                                                                              \
        } else {                                                                                                       \
            const uint32_t f = o + ((ODD) ? (MI) : (MA));                                                              \
            S32(p) = w; UPD;                                                                                           \
            SAP_STEP(DN);                                                                                              \
        }                                                                                                              \
    }                                                                                                                  \
    st->p = p; st->w = w; st->qp = qp;                                                                                 \
}
#define SAP_RUNS(AX, MI, MA)                                                                                           \
    SAP_RUN(sap_mindn_##AX, AX, MI, MA, 1, S16(f) = (uint16_t)((p - base) >> 2), 1)                                    \
    SAP_RUN(sap_maxup_##AX, AX, MI, MA, 0, S16(f) = (uint16_t)(S16(f) - 1), 0)                                         \
    SAP_RUN(sap_maxdn_##AX, AX, MI, MA, 1, S16(f) = (uint16_t)(S16(f) + 1), 0)                                         \
    SAP_RUN(sap_minup_##AX, AX, MI, MA, 0, S16(f) = (uint16_t)(S16(f) - 1), 1)
SAP_RUNS(0, 8, 0xA)
SAP_RUNS(1, 0, 4)
SAP_RUNS(2, 2, 6)
typedef void (*sap_run_fn)(sap_st *, uint32_t, uint32_t, const uint32_t *, uint32_t *, uint32_t);
/* a whole run: the pending pair calls flushed whenever the array fills, and at the end */
static inline __attribute__((always_inline)) uint32_t sap_run(const sap_run_fn fn, const int ax, const int rem, sap_st *st,
                                                              const uint32_t key, const int dn, const uint32_t hb,
                                                              const uint32_t *g, uint32_t *q, const uint32_t base,
                                                              const uint32_t a0, const uint32_t h, const uint32_t id,
                                                              const uint32_t t0, const uint32_t t1, uint32_t v0) {
    if ((int32_t)(dn ? key - (st->w & 0xFFFFu) : (st->w & 0xFFFFu) - key) >= 0) return v0;   /* nothing to pass: no call */
    for (;;) {
        st->qp = q;
        fn(st, key, hb, g, q + SAP_PEND, base);
        if (st->qp != q) v0 = sap_calls(ax, rem, a0, h, id, t0, t1, q, (uint32_t)(st->qp - q), v0);
        if ((int32_t)(dn ? key - (st->w & 0xFFFFu) : (st->w & 0xFFFFu) - key) >= 0) return v0;
    }
}
/* one axis: L = the list's {data, n} record, MI / MA = the handle's min / max index fields, n* = the new keys */
static inline __attribute__((always_inline)) uint32_t sap_axis(const int ax, const sap_run_fn *fn, const uint32_t a0,
                                                               const uint32_t L, const uint32_t MI, const uint32_t MA,
                                                               const uint32_t hb, const uint32_t h, const uint32_t id,
                                                               const uint32_t nmin, const uint32_t nmax,
                                                               const uint32_t t0, const uint32_t t1, uint32_t v0) {
    const uint32_t base = S32(L);
    uint32_t g[4], q[SAP_PEND];
    if (ax == 0) { g[0] = S32(h); g[1] = S32(h + 4); g[2] = g[3] = 0; }
    else if (ax == 1) { g[0] = S16(h + 0xA); g[1] = S16(h + 8); g[2] = S16(h + 6); g[3] = S16(h + 2); }
    else { g[0] = S16(h + 4); g[1] = S16(h); g[2] = S16(h + 0xA); g[3] = S16(h + 8); }
    sap_st st;
    uint32_t p0;
    /* min down: pass entries above nmin; a passed edge's index becomes its new slot; a passed max edge adds the pair */
    p0 = st.p = base + ((uint32_t)S16(h + MI) << 2); st.w = S32(st.p - 4);
    v0 = sap_run(fn[0], ax, 0, &st, nmin, 1, hb, g, q, base, a0, h, id, t0, t1, v0);
    if (st.p != p0) S16(st.p + 2) = (uint16_t)id;
    S16(h + MI) = (uint16_t)((st.p - base) >> 2); S16(st.p) = (uint16_t)nmin;
    /* max up: pass entries below nmax; a passed index moves down one; a passed min edge adds the pair */
    p0 = st.p = base + ((uint32_t)S16(h + MA) << 2); st.w = S32(st.p + 4);
    v0 = sap_run(fn[1], ax, 0, &st, nmax, 0, hb, g, q, base, a0, h, id, t0, t1, v0);
    if (st.p != p0) S16(st.p + 2) = (uint16_t)id;
    S16(h + MA) = (uint16_t)(S16(h + MA) + ((st.p - p0) >> 2));
    /* max down: pass entries above nmax; a passed index moves up one; a passed min edge removes the pair */
    p0 = st.p = base + ((uint32_t)S16(h + MA) << 2); st.w = S32(st.p - 4);
    v0 = sap_run(fn[2], ax, 1, &st, nmax, 1, hb, g, q, base, a0, h, id, t0, t1, v0);
    if (st.p != p0) S16(st.p + 2) = (uint16_t)id;
    S16(h + MA) = (uint16_t)(S16(h + MA) - ((p0 - st.p) >> 2)); S16(st.p) = (uint16_t)nmax;
    /* min up: pass entries below nmin; a passed index moves down one; a passed max edge removes the pair */
    p0 = st.p = base + ((uint32_t)S16(h + MI) << 2); st.w = S32(st.p + 4);
    v0 = sap_run(fn[3], ax, 1, &st, nmin, 0, hb, g, q, base, a0, h, id, t0, t1, v0);
    if (st.p != p0) S16(st.p + 2) = (uint16_t)id;
    S16(h + MI) = (uint16_t)(S16(h + MI) + ((st.p - p0) >> 2)); S16(st.p) = (uint16_t)nmin;
    return v0;
}
static const sap_run_fn sap_fn0[4] = { sap_mindn_0, sap_maxup_0, sap_maxdn_0, sap_minup_0 },
                        sap_fn1[4] = { sap_mindn_1, sap_maxup_1, sap_maxdn_1, sap_minup_1 },
                        sap_fn2[4] = { sap_mindn_2, sap_maxup_2, sap_maxdn_2, sap_minup_2 };
typedef struct { uint32_t a0, id, t0, t1, v0; } sap_arg;
#define SAP_AXIS(K, L, MI, MA) static __attribute__((noinline)) uint32_t sap_axis_##K(const sap_arg *a, uint32_t hb, uint32_t nmin, uint32_t nmax) { \
    return sap_axis(K, sap_fn##K, a->a0, a->a0 + (L), MI, MA, hb, hb + (a->id << 4), a->id, nmin, nmax, a->t0, a->t1, a->v0); }
SAP_AXIS(0, 0xAC, 8, 0xA)
SAP_AXIS(1, 0xB8, 0, 4)
SAP_AXIS(2, 0xC4, 2, 6)
/* one handle's three axes (lists sap+0xAC: indices +8/+0xA, sap+0xB8: +0/+4, sap+0xC4: +2/+6), shared by both natives.
 * Most axes of most updates: both keys stay between their neighbours, none of the four runs would pass an entry, and only
 * the two keys are written (next to each other the two ends see the other's new key). */
static __attribute__((noinline)) uint32_t sap_move(const uint32_t a0, const uint32_t id, const uint32_t *nk, const uint32_t t0,
                                                   const uint32_t t1, uint32_t v0) {
    const uint32_t hb = S32(a0 + 0xA0);
    uint32_t h = hb + (id << 4) + 8, L = a0 + 0xAC;
    for (int k = 0; k < 3; k++, nk++, L += 12) {
        const uint32_t base = S32(L), p = base + ((uint32_t)S16(h) << 2), e = base + ((uint32_t)S16(h + (k ? 4 : 2)) << 2);
        const uint32_t nmin = nk[0], nmax = nk[3];
        h -= k ? -2 : 8;
        if (nmin >= S16(p - 4) && S16(e + 4) >= nmax && (e - 4 == p ? nmin <= nmax : nmax >= S16(e - 4) && S16(p + 4) >= nmin)) {
            S16(p) = (uint16_t)nmin; S16(e) = (uint16_t)nmax;
            continue;
        }
        const sap_arg a = { a0, id, t0, t1, v0 };
        v0 = (k == 0 ? sap_axis_0 : k == 1 ? sap_axis_1 : sap_axis_2)(&a, hb, nmin, nmax);
    }
    return v0;
}
/* noted moves of the player's proxy (dc_proxy.c): made first when this update or ray could see where it is */
extern uint32_t dc_px_on, dc_sw_key;
void dc_px_moved(uint32_t sap, uint32_t ids, uint32_t n);
void dc_px_tie(uint32_t sap, const uint32_t *nk);
void dc_px_ray(uint32_t sap, uint32_t in, uint32_t col);
uint32_t __wrap_func_0060A860(GF_ARGS) {
    uint32_t v0 = 0;
    if (dc_px_on) dc_px_moved(a0, a1, a3);
    dc_sw_key = 0;   /* the lists change: func_00611EC0's kept marks */
    const uint32_t end = a1 + (a3 << 2);
    for (uint32_t ip = a1, b = a2; ip < end; ip += 4, b += 0x20) {
        const uint32_t nk[6] = { (S32(b) >> 15) & 0xFFFEu, (S32(b + 4) >> 15) & 0xFFFEu, (S32(b + 8) >> 15) & 0xFFFEu,
                                 (S32(b + 0x10) >> 15) | 1u, (S32(b + 0x14) >> 15) | 1u, (S32(b + 0x18) >> 15) | 1u };
        if (dc_px_on) dc_px_tie(a0, nk);
        v0 = sap_move(a0, S32(S32(ip)), nk, t0, t1, v0);
    }
    return v0;
}

/* func_006093C0 (sap, ids, aabbs, count, add_vec, rem_vec): the same broadphase update from float AABBs (bin2asm, MW
 * -O0 Havok, 5280 B; 32 B per entry: min xyzw at +0, max xyzw at +0x10). Each bound is quantised first:
 *   v = (bound + offset) * scale (offset: sap+0x40.. for min, sap+0x50.. for max; scale sap+0x60..);
 *   v = v < D_007792A0[i] ? v : D_007792A0[i] (65532);  v = v <= D_0081CB90[i] ? D_0081CB90[i] : v (0);
 *   v += D_00826ED0[i] (65536);  key = (u16)(bits(v) >> 7); min & 0xFFFE, max | 1
 * (same float operations in the same order, the constants read from the game's data as the original does; the w
 * lane is computed by the original and never read). Then the three axes exactly as func_0060A860 above.
 * b194p DR PROF, windows 14-16: 1.2-1.4 % of all samples (3.6 ms per rendered frame), 8 samples in window 11. */
static inline uint32_t sap_q(uint32_t bound, uint32_t off, uint32_t sc, uint32_t i) {
    float v = *(const float *)(uintptr_t)(bound + i) + *(const float *)(uintptr_t)(off + i);
    v = v * *(const float *)(uintptr_t)(sc + i);
    const float c1 = *(const float *)(uintptr_t)(0x007792A0u + i), c2 = *(const float *)(uintptr_t)(0x0081CB90u + i);
    v = v < c1 ? v : c1;
    v = v <= c2 ? c2 : v;
    v = v + *(const float *)(uintptr_t)(0x00826ED0u + i);
    union { float f; uint32_t u; } w; w.f = v;
    return (w.u >> 7) & 0xFFFFu;
}
uint32_t __wrap_func_006093C0(GF_ARGS) {
    uint32_t v0 = 0;
    if (dc_px_on) dc_px_moved(a0, a1, a3);
    dc_sw_key = 0;   /* the lists change: func_00611EC0's kept marks */
    const uint32_t end = a1 + (a3 << 2);
    for (uint32_t ip = a1, b = a2; ip < end; ip += 4, b += 0x20) {
        const uint32_t nk[6] = { sap_q(b, a0 + 0x40, a0 + 0x60, 0) & 0xFFFEu, sap_q(b, a0 + 0x40, a0 + 0x60, 4) & 0xFFFEu,
                                 sap_q(b, a0 + 0x40, a0 + 0x60, 8) & 0xFFFEu, sap_q(b + 0x10, a0 + 0x50, a0 + 0x60, 0) | 1u,
                                 sap_q(b + 0x10, a0 + 0x50, a0 + 0x60, 4) | 1u, sap_q(b + 0x10, a0 + 0x50, a0 + 0x60, 8) | 1u };
        if (dc_px_on) dc_px_tie(a0, nk);
        v0 = sap_move(a0, S32(S32(ip)), nk, t0, t1, v0);
    }
    return v0;
}

/* CSD (HUD) cast tree draw walk, bin2asm units (decomp reading: src/gameplay/v20_func_00289BA0.cpp).
 * func_00289BA0 (ctx, i, src, src3, src4, a5, parent, a7, f12, f13; stack: flags, depth): node = ctx->nodes + i * 0x144;
 *   +0x80 = depth > 0 ? parent : 0; flags & 8: func_0028E290 (node, src->p4[i], a7, a5), node +0x7C = 0; flags & 2:
 *   +0x7C = 0; flag bits 0x78000 from a parent with 0x8000, else a node with 0x100000 skips its own draw and subtree;
 *   draw: node stack push func_0028D560 (node), func_00289F10 (below), 0x100000 from 0x80000, first child
 *   (src->pC[i].a) recursion with depth + 1, parent / ctx+8 updates, node stack pop func_0028D5D0 (); then the next
 *   sibling (src->pC[i].b) at the same depth; node +0x140 = 1. Push / pop native (below).
 * func_00289F10 (node, anim, e8, a3, parent, a7, flags, t3, f12, f13): with node +0x8C and anim +8 set and !(flags & 1)
 *   and !(+0x7C & 0x80000): func_0028A0A0 (all arguments, t0 = a7), dirty bits 0x18000 / 0x28000 / 0x48000 for changed
 *   +0x28 / +0x44 / +0x40, func_0028ACE0 on a +0x40 change, func_0028A7D0 + 0x48000 unless the colour bits 0xF00 are all
 *   set; then func_0028A380 (node, anim, parent, a7) when +0x7C & 0x8000.
 *   Not the original (draw data only, hw-game): the original marks 0x18000 / 0x48000 on every pass of a node whose
 *   transform / vertex colour channels are still animated, and a mark redraws the node's whole subtree. Here a mark is
 *   set only when a channel really changed, or the node was not drawn since its buffers were made (node +0x140 bits 1 /
 *   2, cleared with the word by the rebuilds 0028E300 / 0028E420; 0028ACE0 carries positions and colours over to its new
 *   buffers): the skipped redraw would have stored what is there.
 * Same loads / stores / calls in the same order as the translations; the callees get the arguments their argument masks
 * read (build/game/argmask_eff.txt: 0028E290 4, 0028A0A0 8+8, 0028ACE0 3 (+ f14-f19 at this
 * site), 0028A7D0 1, 0028A380 4). Native, the recursion takes flags / depth as plain arguments (no 64 B stack-argument
 * copy per node). v0 = the last call's. g67 DR PROF: 00289BA0 0.59 ms/frame + its stack-argument memcpy ~0.37,
 * 00289F10 0.16. */
uint32_t func_0028E290(GF_ARGS);
uint32_t func_0028A0A0(GF_ARGS);
uint32_t func_0028ACE0(GF_ARGS);
uint32_t func_0028A7D0(GF_ARGS);
uint32_t func_0028A380(GF_ARGS);
#define GF_FREST f12, f13, f14, f15, f16, f17, f18, f19
/* CSD node stack (bin2asm units): vector<u32> {cap, size, data} at *gp-0x4E0C (0x873164).
 * func_0028D560 (node): gp-0x4E08 = data[size - 1]; func_000D71D0 (vec, data + size, 1, &node) (vector insert of 1);
 *   gp-0x4E04 = data[size - 1] (re-read). The insert's own fast path is native: size <= 0x3FFFFFFE, cap >= size + 1,
 *   the value pointer outside [end + 4 .. end) (it is a static here, never in the vector): data[size] = node,
 *   size + 1 (v0 0: the translated insert never sets it there); anything else runs the translated insert.
 * func_0028D5D0 (): size - 1. g67 DR PROF: 000D71D0 0.23 ms/frame (every caller is 0028D560). */
#define CSD_STK 0x00873164u
uint32_t func_000D71D0(GF_ARGS);
static uint32_t gf_csd_val;
static uint32_t gf_csd_push(uint32_t node) {
    uint32_t v0 = 0;
    const uint32_t vec = S32(CSD_STK);
    S32(CSD_STK + 4) = S32(S32(vec + 8) + (S32(vec + 4) << 2) - 4);
    const uint32_t size = S32(vec + 4), pos = S32(vec + 8) + (size << 2), vp = (uint32_t)(uintptr_t)&gf_csd_val;
    gf_csd_val = node;
    if (size <= 0x3FFFFFFEu && !(S32(vec) < size + 1)) {
        const uint32_t end = S32(vec + 8) + (S32(vec + 4) << 2);
        uint32_t s3 = vp;
        if (!(s3 < end + 4) && s3 < end) s3 += 4;   /* the original's aliasing fix-up (never taken: vp is native) */
        S32(pos) = S32(s3);
        S32(vec + 4) = S32(vec + 4) + 1;
    } else v0 = func_000D71D0(vec, pos, 1, vp, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    const uint32_t v = S32(CSD_STK);
    S32(CSD_STK + 8) = S32(S32(v + 8) + (S32(v + 4) << 2) - 4);
    return v0;
}
uint32_t __wrap_func_0028D560(uint32_t a0) { return gf_csd_push(a0); }
static void gf_csd_pop(void) { const uint32_t vec = S32(CSD_STK); S32(vec + 4) = S32(vec + 4) - 1; }
uint32_t __wrap_func_0028D5D0(void) { gf_csd_pop(); return 0; }
/* func_0028A7D0 (node): the four vertex colours +0x48 into every source quad; here only words that differ are stored.
 * Returns whether one did. */
static int gf_csd_vcol(uint32_t n) {
    const uint32_t st = S32(n + 0x94) ? 20u : 12u;
    uint32_t s = S32(n + 0x8C) + 8u, d = 0;
    for (int32_t i = (int32_t)S32(n + 0x88); i > 0; i--)
        for (uint32_t j = 0; j < 4; j++, s += st) {
            const uint32_t c = S32(n + 0x48 + 4 * j), x = S32(s) ^ c;
            if (x) { d |= x; S32(s) = c; }
        }
    return d != 0;
}
#define CSD_TINTED 2u   /* node +0x140: the drawn colours are current (bit 0 = the original's ready flag) */
#define CSD_PLACED 4u   /* node +0x140: matrix and drawn positions are current */
static uint32_t gf_csd_cast(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2,
                            uint32_t t3, float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19) {
    uint32_t v0 = 0, v1;
    if (!S32(a0 + 0x8C)) return v0;
    if (!S32(a1 + 8)) return v0;
    if (t2 & 1) v1 = S32(a0 + 0x7C);
    else {
        const uint32_t s2 = S32(a0 + 0x7C);
        if (!(s2 & 0x80000)) {
            const uint32_t s1 = S32(a0 + 0x28), s0 = S32(a0 + 0x44);
            const uint32_t p0 = S32(a0 + 0x2C), p1 = S32(a0 + 0x30), p2 = S32(a0 + 0x34), p3 = S32(a0 + 0x38), p4 = S32(a0 + 0x3C);
            const float f20 = *(volatile float *)(uintptr_t)(a0 + 0x40);
            const int s7 = (s2 & 0xF00) == 0xF00;
            v0 = func_0028A0A0(a0, a1, a2, a3, t1, t1, t2, t3, GF_FREST);
            if (!(s2 & 0x200000) && (!(S32(a0 + 0x140) & CSD_PLACED) || ((p0 ^ S32(a0 + 0x2C)) | (p1 ^ S32(a0 + 0x30)) |
                    (p2 ^ S32(a0 + 0x34)) | (p3 ^ S32(a0 + 0x38)) | (p4 ^ S32(a0 + 0x3C)))))
                S32(a0 + 0x7C) = S32(a0 + 0x7C) | 0x18000;
            if (s1 != S32(a0 + 0x28)) S32(a0 + 0x7C) = S32(a0 + 0x7C) | 0x28000;
            if (s0 != S32(a0 + 0x44)) S32(a0 + 0x7C) = S32(a0 + 0x7C) | 0x48000;
            const float f0 = *(volatile float *)(uintptr_t)(a0 + 0x40);
            if (!(f20 == f0)) v0 = func_0028ACE0(a0, a1, t1, 0, 0, 0, 0, 0, 0, 0, f14, f15, f16, f17, f18, f19);
            if (!s7 && (gf_csd_vcol(a0) || !(S32(a0 + 0x140) & CSD_TINTED)))
                S32(a0 + 0x7C) = S32(a0 + 0x7C) | 0x48000;
        }
        v1 = S32(a0 + 0x7C);
    }
    if (v1 & 0x8000) {
        v0 = func_0028A380(a0, a1, t0, t1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        S32(a0 + 0x140) = S32(a0 + 0x140) | (v1 >> 17 & CSD_TINTED) | (v1 >> 14 & CSD_PLACED);
    }
    return v0;
}
uint32_t __wrap_func_00289F10(GF_ARGS) { return gf_csd_cast(a0, a1, a2, a3, t0, t1, t2, t3, GF_FREST); }
static uint32_t gf_csd_tree(uint32_t ctx, uint32_t i, uint32_t s, uint32_t s3, uint32_t s4, uint32_t a5, uint32_t parent,
                            uint32_t a7, uint32_t flags, uint32_t depth, float f12, float f13, float f14, float f15,
                            float f16, float f17, float f18, float f19) {
    uint32_t v0 = 0;
    const uint32_t s0 = i * 0x144u, node = S32(ctx + 4) + s0;
    S32(node + 0x80) = (int32_t)depth > 0 ? parent : 0;
    if (flags & 8) {
        const uint32_t an = S32(S32(s + 4) + (i << 2));
        v0 = func_0028E290(S32(ctx + 4) + s0, an, a7, a5, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        S32(S32(ctx + 4) + s0 + 0x7C) = 0;
    }
    if (flags & 2) S32(S32(ctx + 4) + s0 + 0x7C) = 0;
    int skip = 0;
    if (parent && (S32(parent + 0x7C) & 0x8000)) {
        const uint32_t w = S32(node + 0x7C) & 0xFFF87FFFu;
        S32(node + 0x7C) = w;
        S32(node + 0x7C) = w | (S32(parent + 0x7C) & 0x78000u);
    } else {
        const uint32_t w = S32(node + 0x7C);
        if (w & 0x100000) skip = 1;
        else S32(node + 0x7C) = w & 0xFFF87FFFu;
    }
    if (!skip) {
        v0 = gf_csd_push(S32(ctx + 4) + s0);
        if (s3) {
            const uint32_t n = S32(ctx + 4) + s0, ap = S32(s + 4) + (i << 2), e8 = S32(s3 + 4) + (i << 3);
            const uint32_t x = s4 ? S32(S32(s4) + (i << 2)) : 0;
            v0 = gf_csd_cast(n, S32(ap), e8, x, parent, a7, flags, a7, GF_FREST);
        } else {
            const uint32_t an = S32(S32(s + 4) + (i << 2));
            v0 = gf_csd_cast(S32(ctx + 4) + s0, an, 0, 0, parent, a7, flags, a7, GF_FREST);
        }
        const uint32_t w = S32(node + 0x7C);
        if (w & 0x80000) S32(node + 0x7C) = w | 0x100000;
        else {
            S32(node + 0x7C) = w & 0xFFEFFFFFu;
            if (parent) S32(node + 0x7C) = S32(node + 0x7C) & 0xFFEFFFFFu;
        }
        const int32_t c = (int32_t)S32(S32(s + 0xC) + (i << 3));
        if (c >= 0) v0 = gf_csd_tree(ctx, (uint32_t)c, s, s3, s4, a5, node, a7, flags, depth + 1, GF_FREST);
        if (!(S32(node + 0x7C) & 0x100000)) {
            if (parent) S32(parent + 0x7C) = S32(parent + 0x7C) & 0xFFEFFFFFu;
            S32(ctx + 8) = 0;
        }
        gf_csd_pop(); v0 = 0;
    }
    const int32_t c2 = (int32_t)S32(S32(s + 0xC) + (i << 3) + 4);
    if (c2 >= 0) v0 = gf_csd_tree(ctx, (uint32_t)c2, s, s3, s4, a5, parent, a7, flags, depth, GF_FREST);
    S32(node + 0x140) = S32(node + 0x140) | 1;
    return v0;
}
uint32_t __wrap_func_00289BA0(GF_ARGS) {   /* stack arguments: flags at caller sp+0, depth at sp+8 */
    const uint32_t sp = dc_mips_argsp;
    return gf_csd_tree(a0, a1, a2, a3, t0, t1, t2, t3, S32(sp), S32(sp + 8), GF_FREST);
}

/* func_001F7B00 (obj): per-task switch-state step (called by the task walk for many tasks; src/asm/asm_func_001F7B00.cpp),
 * with its leaf callees inlined: on the s8 state block o = obj+0xA8 (+0xC enable, +0xD current, +0xE previous, +4 / +8
 * pointers to two input bytes): 0 if !enable -> 1; else (func_002EA860) previous = current, current = (input0 == 1 ||
 * input1 == 1) (func_002D97D0); if current != previous (func_002EA8B0): obj's virtual 0x64 (obj, current) (resolved as
 * the translation's jalr, stack-argument pointer published), then bit 0 of obj+0x54 and obj+0x80 (func_001F7C00 /
 * func_001F7C60) cleared when current (re-read) != 0, set otherwise; returns current (re-read) != 0. Same loads / stores
 * in the same order as the translated chain. g67 DR PROF: 0.29 ms/frame self + 0.31 in its leaves (002EA850 0.14,
 * 002D97D0 0.09, 002EA860 0.08), all paged code. */
#define S8(a) (*(volatile int8_t *)(uintptr_t)(a))
static gf_ic_t gf_ic_sw;
uint32_t __wrap_func_001F7B00(GF_ARGS) {
    const uint32_t o = a0 + 0xA8;
    if (!S8(o + 0xC)) return 1;
    S8(o + 0xE) = S8(o + 0xD);
    int8_t cur = 0;
    for (uint32_t i = 0; i < 2; i++)
        if (*(volatile uint8_t *)(uintptr_t)GF_W32(o + 4 + 4 * i) == 1) { cur = 1; break; }
    S8(o + 0xD) = cur;
    if (S8(o + 0xD) != S8(o + 0xE)) {
        const uint32_t v = (uint32_t)(int32_t)S8(o + 0xD), jt = GF_VT(a0, 0x64);
        uint32_t frame[2] = { 0, 0 };
        dc_mips_argsp = (uint32_t)(uintptr_t)frame;
        gf_ic(&gf_ic_sw, jt)(a0, v, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
        if (S8(o + 0xD)) { GF_W32(a0 + 0x54) = GF_W32(a0 + 0x54) & ~1u; GF_W32(a0 + 0x80) = GF_W32(a0 + 0x80) & ~1u; }
        else { GF_W32(a0 + 0x54) = GF_W32(a0 + 0x54) | 1u; GF_W32(a0 + 0x80) = GF_W32(a0 + 0x80) | 1u; }
    }
    return S8(o + 0xD) != 0;
}

/* func_00109E00 (tree, dt): timer-owner tree update (decomp src/gameplay/t01_func_00109E00.cpp; MSL red-black tree:
 * count +0, header +4, leftmost +0xC; node: left +0, right +4, parent | colour +8, owner +0x10), with its leaves
 * inlined: per owner whose first byte is 0 (func_0010BBE0), func_0010C0E0 (owner, dt) (src/gameplay/t06_func_0010C0E0.cpp):
 * owner list {count +0x1C, end node +0x20, head +0x24}, node {next +4, t +8}: each t -= dt; a node reaching t <= 0 runs
 * the owner's virtual and is erased. Native: when no node of the list reaches t - dt <= 0 (a side-effect-free pre-scan),
 * the t -= dt stores in list order; otherwise the whole call goes to func_0010C0E0 (owner, dt: all the decomp C reads; its
 * virtual gets (owner, value)) with nothing written. Iterator
 * increment (func_000FEA60) inline: leftmost of the right subtree, else climb while not the parent's left child. v0 0
 * (the translation's last call is func_000FEA60). g67 DR PROF: 00109E00 0.25 ms/frame, 000FEA60 0.19, 0010C0E0 0.14,
 * 0010BBE0 0.05 (00109E00 / 0010C0E0 paged code). */
uint32_t func_0010C0E0(GF_ARGS);
#define GF_F32(a) (*(volatile float *)(uintptr_t)(a))
static inline __attribute__((always_inline)) uint32_t gf_tree_next(uint32_t i) {   /* func_000FEA60 */
    uint32_t r = S32(i + 4), l;
    if (r) { while ((l = S32(r))) r = l; return r; }
    while (r = S32(i + 8) & ~1u, i != S32(r)) i = r;
    return r;
}
/* dc_gf_timers: 0 when no owner of the tree has a timer; the walk (~680 owners) then reads and changes nothing that
 * matters. A timer gets into a list only in func_0010BFA0 (one list insert, func_0010C9A0, one caller), an owner into the
 * tree only in func_00109F00 (main code, and code overlays: tools/overlays.py links their calls to the wrap): both set
 * it. The walk clears it first and sets it again for every list it finds in use.
 * Set after the insert as well as before: a walk on another thread between the first store and the insert finds the
 * list still empty and clears it. */
volatile uint32_t dc_gf_timers = 1;
#ifdef __sh__
uint32_t __real_func_0010BFA0(GF_ARGS);
uint32_t __wrap_func_0010BFA0(GF_ARGS) {
    dc_gf_timers = 1;
    const uint32_t r = __real_func_0010BFA0(a0, a1, GF_REST);
    dc_gf_timers = 1;
    return r;
}
uint32_t __real_func_00109F00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t __wrap_func_00109F00(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    dc_gf_timers = 1;
    const uint32_t r = __real_func_00109F00(a0, a1, a2, a3);
    dc_gf_timers = 1;
    return r;
}
#endif
uint32_t __wrap_func_00109E00(GF_ARGS) {
    if (!S32(a0) || !dc_gf_timers) return 0;
    dc_gf_timers = 0;
    const uint32_t e = a0 + 4;
    for (uint32_t i = S32(a0 + 0xC), nx; i != e; i = nx) {
        const uint32_t o = S32(i + 0x10);
        nx = gf_tree_next(i);   /* before the owner's work, so that the next owner's line comes in meanwhile */
        if (nx != e) __builtin_prefetch((const void *)(uintptr_t)S32(nx + 0x10));
        if (!S32(o + 0x1C)) continue;
        dc_gf_timers = 1;
        if (!*(volatile uint8_t *)(uintptr_t)o) {
            const uint32_t le = o + 0x20;
            uint32_t n = S32(o + 0x24);
            while (n != le && !(GF_F32(n + 8) - f12 <= 0.0f)) n = S32(n + 4);
            if (n != le) {   /* its virtual may change the tree: the successor as the original finds it, after the call */
                func_0010C0E0(o, 0, 0, 0, 0, 0, 0, 0, f12, 0, 0, 0, 0, 0, 0, 0);
                nx = gf_tree_next(i);
            }
            else for (n = S32(o + 0x24); n != le; n = S32(n + 4)) GF_F32(n + 8) = GF_F32(n + 8) - f12;
        }
    }
    return 0;
}

/* Texture-swap list lookups (decomp src/gameplay/t76_func_00509500.cpp, s171_func_005096A0.cpp; both paged code with
 * 10 / 16 callers). List: count +0x14, end node +0x18, head +0x1C; node {next +4, key +0x10, ...}.
 * func_00509500 (self, &key, b): -1 for key 0 or an empty list; 1 when (key, b) equals the cached pair (+0xC, +0x10);
 * else the first node with that key (the end node if none, as the original), cache = (key, b), then
 * func_00509C50 (node+8, self+8 word) when node+0x2C is 0, func_00509D80 (node+8, b), and
 * func_0051EDE0 (node+0x1C word, re-read after the calls) as the result. func_005096A0 (list, &key): the value
 * (+0x1C) of the first node with that key, 0 if none or the count is 0. Same loads / stores in the same order; the
 * callees get the arguments the decomp passes. g75 W10 DR: 00509500 0.28 ms/frame, 005096A0 0.21.
 * The key search (gf_tx_find) tests four nodes a step in one block: the list is a ring through the end node (end + 4 =
 * head word, end + 0x10 = a list word), so reading up to three nodes past the stop only reads ring nodes / list words;
 * no store. Same first node as the one-node loop. tex-b57 DR PROF: 00509500 0.59 ms/frame, ~all of it in that loop
 * (two Flycast blocks a node).
 * Lookup memo (hw-game: the search was ~100 nodes with a data miss each, 40-60 times an update): per key & 127 the node
 * the last search of this list found, taken when its key word still matches. Keys are unique (func_00509850 hands out an
 * unused one) and never rewritten in a node, so a remembered node is wrong only after the list changed: its node
 * erase (func_0050A020 range, func_0050A0E0 one) and insert (func_0050A170) forget everything (ld --wrap; insert too, so
 * that a list made anew at the same address starts empty). */
uint32_t func_00509C50(uint32_t, uint32_t);
uint32_t func_00509D80(uint32_t, uint32_t);
uint32_t func_0051EDE0(uint32_t);
#define GF_FLAG(x) ({ uint32_t f_ = (x); __asm__("" : "+r"(f_)); f_; })   /* a 0 / 1 value, kept out of branches */
static inline __attribute__((always_inline)) uint32_t gf_tx_find(uint32_t n, const uint32_t e, const uint32_t key) {
    for (;;) {
        const uint32_t n1 = S32(n + 4), k0 = S32(n + 0x10), n2 = S32(n1 + 4), k1 = S32(n1 + 0x10);
        const uint32_t n3 = S32(n2 + 4), k2 = S32(n2 + 0x10), k3 = S32(n3 + 0x10);
        const uint32_t s0 = GF_FLAG(n == e) | GF_FLAG(k0 == key), s1 = GF_FLAG(n1 == e) | GF_FLAG(k1 == key);
        const uint32_t s2 = GF_FLAG(n2 == e) | GF_FLAG(k2 == key), s3 = GF_FLAG(n3 == e) | GF_FLAG(k3 == key);
        if (s0 | s1 | s2 | s3) return s0 ? n : s1 ? n1 : s2 ? n2 : n3;
        n = S32(n3 + 4);
    }
}
static uint32_t gf_tx_list, gf_tx_memo[128];   /* node per key & 127, of the list gf_tx_list (0: none) */
static inline uint32_t gf_tx_get(uint32_t a0, uint32_t key) {
    if (gf_tx_list == a0) {
        const uint32_t n = gf_tx_memo[key & 127];
        if (n && S32(n + 0x10) == key) return n;
    } else { memset(gf_tx_memo, 0, sizeof gf_tx_memo); gf_tx_list = a0; }
    const uint32_t n = gf_tx_find(S32(a0 + 0x1C), a0 + 0x18, key);
    if (n != a0 + 0x18) gf_tx_memo[key & 127] = n;
    return n;
}
#define GF_TX_CHANGE(f) uint32_t __real_##f(uint32_t, uint32_t, uint32_t, uint32_t); \
    uint32_t __wrap_##f(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) { gf_tx_list = 0; return __real_##f(a0, a1, a2, a3); }
GF_TX_CHANGE(func_0050A020)
GF_TX_CHANGE(func_0050A0E0)
GF_TX_CHANGE(func_0050A170)
uint32_t __wrap_func_00509500(uint32_t a0, uint32_t a1, uint32_t a2) {
    const uint32_t key = S32(a1);
    if (!key || !S32(a0 + 0x14)) return (uint32_t)-1;
    if (S32(a0 + 0xC) == key && S32(a0 + 0x10) == a2) return 1;
    const uint32_t n = gf_tx_get(a0, key);
    S32(a0 + 0xC) = key;
    S32(a0 + 0x10) = a2;
    if (!S32(n + 0x2C)) func_00509C50(n + 8, S32(a0 + 8));
    func_00509D80(n + 8, a2);
    return func_0051EDE0(S32(n + 0x1C));
}
uint32_t __wrap_func_005096A0(uint32_t a0, uint32_t a1) {
    if (!S32(a0 + 0x14)) return 0;
    const uint32_t e = a0 + 0x18, n = gf_tx_get(a0, S32(a1));
    return n == e ? 0 : S32(n + 0x1C);
}

/* Havok wavelet block decode, step 1: func_005465C0 (src, hdr, dst, size) (bin2asm unit; night stages). hdr {bits +0,
 * fill +4, n0 +8}: n0 raw words copied (the count re-read per word), then n = ((size - 4 n0) * 8) / bits elements (the
 * translation leaves n 0 for bits 0), each either the fill value (its bit set in the byte mask that follows the raw
 * words, LSB first) or the next `bits`-wide code from the 16-bit little-endian stream after the mask: bits 8 -> one
 * byte, 16 -> two, else packed into a 16-bit output stream (+ a final partial byte pair). Returns the bytes read,
 * (bits * coded + 32 n0 + n + 7) / 8. Same loads / stores in the same order as the translation, all in 32 bits (the
 * translation's 64-bit register images only ever feed their low words). g67 n3c PROF: 0.84 ms/frame. */
#define U8M(a) (*(volatile uint8_t *)(uintptr_t)(a))
uint32_t __wrap_func_005465C0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    uint32_t t0 = S32(a1 + 8), v0 = S32(a1), n = 0, t1 = 0;
    const uint32_t v1 = (a3 - (t0 << 2)) << 3;
    if (v0) n = v1 / v0;
    if (t0) {
        uint32_t s = a0, d = a2;
        do { t1++; S32(d) = S32(s); s += 4; t0 = S32(a1 + 8); d += 4; } while (t1 < t0);
    }
    a0 += t0 << 2; a2 += t0 << 2;
    const uint32_t bits = S32(a1);
    uint32_t mp = a0;                                   /* fill mask bytes */
    a0 += (n + 7) >> 3;
    uint32_t t6 = (U8M(a0) | ((uint32_t)U8M(a0 + 1) << 8)) & 0xFFFF, t5 = 0, t4 = 16, m = 1;
    uint32_t mask = ((1u << (bits & 31)) - 1) & 0xFFFF;
    t0 = 0; t1 = 0; a0 += 2;
    if (bits == 16) {
        const uint32_t fv = S32(a1 + 4), lo = fv & 0xFF, hi = (fv >> 8) & 0xFF;
        for (uint32_t i = 0; i < n; i++) {
            if (U8M(mp) & m) { U8M(a2) = (uint8_t)lo; U8M(a2 + 1) = (uint8_t)hi; a2 += 2; }
            else {
                const uint32_t s0 = t4;
                if ((int32_t)s0 < 16) {
                    t4 = (t4 + 16) & 0xFF;
                    t6 |= ((U8M(a0) | ((uint32_t)U8M(a0 + 1) << 8)) & 0xFFFF) << (s0 & 31); a0 += 2;
                }
                const uint32_t w = t6 & 0xFFFF;
                U8M(a2) = (uint8_t)w; t6 >>= 16; t1++; U8M(a2 + 1) = (uint8_t)(w >> 8); a2 += 2;
                t4 = (t4 - 16) & 0xFF;
            }
            m = (m << 1) & 0xFF; if (!m) { m = 1; mp++; }
        }
    } else if (bits == 8) {
        for (uint32_t i = 0; i < n; i++) {
            if (U8M(mp) & m) { U8M(a2) = (uint8_t)S32(a1 + 4); a2++; }
            else {
                const uint32_t t5b = t4;
                if ((int32_t)t5b < 8) {
                    t4 = (t4 + 16) & 0xFF;
                    t6 |= ((U8M(a0) | ((uint32_t)U8M(a0 + 1) << 8)) & 0xFFFF) << (t5b & 31); a0 += 2;
                }
                const uint32_t w = t6 & 0xFFFF & mask;
                t6 >>= 8; t1++; U8M(a2) = (uint8_t)w; a2++;
                t4 = (t4 - 8) & 0xFF;
            }
            m = (m << 1) & 0xFF; if (!m) { m = 1; mp++; }
        }
    } else {
        for (uint32_t i = 0; i < n; i++) {
            const uint32_t s0 = t0;
            if (U8M(mp) & m) {
                const uint32_t v = S32(a1 + 4) << (s0 & 31);
                t0 = (s0 + U8M(a1)) & 0xFF;
                t5 |= v;
            } else {
                const uint32_t s1 = S32(a1);
                if (t4 < s1) {
                    const uint32_t hi = U8M(a0 + 1), lo = U8M(a0), o4 = t4;
                    t4 = (t4 + 16) & 0xFF;
                    t6 |= ((lo | (hi << 8)) & 0xFFFF) << (o4 & 31); a0 += 2;
                }
                t0 = (s0 + (s1 & 0xFF)) & 0xFF;
                t5 |= ((t6 & 0xFFFF & mask) & 0xFFFF) << (s0 & 31);
                if ((int32_t)t0 >= 16) { U8M(a2) = (uint8_t)t5; U8M(a2 + 1) = (uint8_t)(t5 >> 8); t0 = (t0 - 16) & 0xFF; t5 >>= 16; a2 += 2; }
                const uint32_t b = S32(a1);
                t1++; t6 >>= (b & 31); t4 = (t4 - (b & 0xFF)) & 0xFF;
                goto next;
            }
            if ((int32_t)t0 >= 16) { U8M(a2) = (uint8_t)t5; U8M(a2 + 1) = (uint8_t)(t5 >> 8); t0 = (t0 - 16) & 0xFF; t5 >>= 16; a2 += 2; }
        next:
            m = (m << 1) & 0xFF; if (!m) { m = 1; mp++; }
        }
        if ((int32_t)t0 > 0) {
            U8M(a2) = (uint8_t)t5;
            if ((int32_t)t0 >= 8) U8M(a2 + 1) = (uint8_t)(t5 >> 8);
        }
    }
    return (t1 * S32(a1) + (S32(a1 + 8) << 5) + n + 7) >> 3;
}

/* Havok wavelet block decode, step 2: func_005469F0 (src, hdr, dst, size, ...) (bin2asm unit). hdr {bits +0 (u8),
 * nraw +1 (u8), scale +4, offset +8}: nraw raw floats (byte copies), then once func_00546DE0 (the table init, while
 * D_008A4658 is 0; skipped return when it stays 0), then size - nraw dequantised values
 * dst[i] = offset + (q + 0.5) * (table[bits] * scale), q unsigned codes of `bits` bits: 8 / 16 from bytes, else a
 * 16-bit little-endian bit stream (the translation's past-the-end consume steps kept). bits 8 with a count divisible
 * by 4 is the VU0 macro path: VF7.x = 0.5 * s + offset, VF10.x = s, per 4 bytes ACC = VF0 + VF7.x, ACC -= VF0 * VF0.w,
 * VF9 = ITOF0 (bytes), VF11 = ACC + VF9 * VF10.x stored 16-aligned; the lane constants are formed once and the VU0
 * registers (VF7 VF8 VF9 VF10 VF11 ACC, with the 128-bit GPR images the translation moves in) end as the
 * translation's. Float operations as the translation's, fp-contract off. v0 = func_00546DE0's when it ran, else 0.
 * g67 n3c PROF: 0.65 ms/frame. */
#define F32M(a) (*(volatile float *)(uintptr_t)(a))
uint32_t func_00546DE0(GF_ARGS);
static inline uint32_t gf_fbits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static inline void gf_vf_gpr(float *vf, uint32_t lo) {   /* qmtc2 of a sign-extended 32-bit GPR image (upper 64 bits 0) */
    const uint32_t w[4] = { lo, (uint32_t)((int32_t)lo >> 31), 0, 0 };
    memcpy(vf, w, 16);
}
__attribute__((optimize("fp-contract=off")))
uint32_t __wrap_func_005469F0(GF_ARGS) {
    uint32_t v0 = 0, s2 = a0, ra0 = a0, i = 0;
    const uint32_t s1 = a1;
    uint32_t s0 = a2;
    for (; (int32_t)i < (int32_t)U8M(s1 + 1); i++) {
        uint8_t b[4];
        b[0] = U8M(s2); b[1] = U8M(s2 + 1); b[2] = U8M(s2 + 2); ra0 = b[3] = U8M(s2 + 3); s2 += 4;
        uint32_t w; memcpy(&w, b, 4); S32(s0 + 4 * i) = w;
    }
    if (!*(volatile int8_t *)(uintptr_t)0x008A4658u) {
        v0 = func_00546DE0(ra0, i, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
        if (!*(volatile int8_t *)(uintptr_t)0x008A4658u) return v0;
    }
    const uint32_t nraw = U8M(s1 + 1), bits = U8M(s1);
    const float sc = F32M(s1 + 4);
    uint32_t cnt = a3 - nraw;
    s0 += nraw << 2;
    const float f3 = F32M(0x00819390u + (bits << 2)) * sc;
    if (bits == 16) {
        for (uint32_t k = 0; k < cnt; k++) {
            const uint32_t lo = U8M(s2);
            const float off = F32M(s1 + 8);
            const uint32_t q = (((U8M(s2 + 1) << 8) & 0xFFFF) | lo) & 0xFFFF;
            s2 += 2;
            float x = (float)(int32_t)q;
            x = 0.5f + x; x = x * f3; F32M(s0 + 4 * k) = off + x;
        }
    } else if (bits == 8) {
        if (!(cnt & 3)) {
            const float base = 0.5f * f3 + F32M(s1 + 8);
            float *vf = &dc_vu0_vf[0][0];
            gf_vf_gpr(dc_vu0_vf[7], gf_fbits(base));
            gf_vf_gpr(dc_vu0_vf[10], gf_fbits(f3));
            uint32_t n4 = cnt >> 2;
            if (n4) {
                float c[4], x[4], o[4];
                uint32_t q[4] = { 0, 0, 0, 0 };
                const float b7 = dc_vu0_vf[7][0], s10 = dc_vu0_vf[10][0];
                for (int l = 0; l < 4; l++) { const float a = vf[l] + b7; c[l] = a - vf[l] * vf[3]; }
                for (; n4; n4--) {
                    const uint32_t w = S32(s2);
                    for (int l = 0; l < 4; l++) { q[l] = (w >> (8 * l)) & 0xFF; x[l] = (float)(int32_t)q[l] / 1.0f; o[l] = c[l] + x[l] * s10; }
                    float *d = (float *)(uintptr_t)(s0 & ~15u);
                    d[0] = o[0]; d[1] = o[1]; d[2] = o[2]; d[3] = o[3];
                    s2 += 4; s0 += 16;
                }
                for (int l = 0; l < 4; l++) {
                    dc_vu0_acc[l] = c[l]; dc_vu0_vf[9][l] = x[l]; dc_vu0_vf[11][l] = o[l];
                    memcpy(&dc_vu0_vf[8][l], &q[l], 4);
                }
            }
        } else {
            for (uint32_t k = 0; k < cnt; k++) {
                const uint32_t q = U8M(s2);
                const float off = F32M(s1 + 8);
                float x = (float)(int32_t)q;
                s2++;
                x = 0.5f + x; x = x * f3; F32M(s0 + 4 * k) = off + x;
            }
        }
    } else {
        const uint32_t mask = ((1u << (bits & 31)) - 1) & 0xFFFF;
        int32_t nb = 0;
        uint32_t buf = 0, k = 0;
        if (cnt)
        for (;;) {
            /* L00546D20: refill while fewer than `bits` bits are buffered (loop exit checked after each refill) */
            uint32_t bb = U8M(s1);
            if (nb < (int32_t)bb) {
                const uint32_t lo = U8M(s2), hi = U8M(s2 + 1);
                s2 += 2;
                buf |= ((((hi << 8) & 0xFFFF) | lo) & 0xFFFF) << (nb & 31);
                nb += 16;
                if (!(k < cnt)) break;
                continue;
            }
            const uint32_t q = buf & 0xFFFF & mask & 0xFFFF;
            if (k < cnt) {
                const float off = F32M(s1 + 8);
                float x = (float)(int32_t)q;
                x = 0.5f + x; x = x * f3; F32M(s0 + 4 * k) = off + x;
            }
            bb = U8M(s1);
            k++; buf >>= (bb & 31); nb -= (int32_t)bb;
        }
    }
    return v0;
}

/* Havok wavelet block decode, step 3: func_00547380 (data, n) (bin2asm unit): inverse transform in place. Once each,
 * the two 8-row coefficient tables are copied 0x819400 -> 0x819500 and 0x819480 -> 0x819580 (flags D_008A4660 /
 * D_008A4668). First 8 values: out[j] = d0 + sum over rows r = 1..7 of d[r] * T[r][j] (rows 0x819510 / 0x819590, 16 B
 * per half), accumulated row by row; d[0] is stored after every row as the original does. Then per level s = 8, 16,
 * ... while s < n: lo[i] += -0.25 (hi[i-1] + hi[i]) for i = 1..s-1, lo[0] += -0.5 hi[0], hi[i] += 0.5 (lo[i] + lo[i+1])
 * for i = 0..s-2, hi[s-1] += 1.0 lo[s-1] (hi = lo + s), then func_005470A0 (data, data, 2s) (interleave) with the
 * other argument registers the translation passes it (a3 = s - 9, t0 = s - 1, t2 / t3 the row pointers' end values,
 * f12-f16 the last row's products; t1, a frame address there, is 0). Float operations as the translation's,
 * fp-contract off. v0: the last func_005470A0 result, else 0. g67 n3c PROF: 0.58 ms/frame. */
uint32_t func_005470A0(GF_ARGS);
__attribute__((optimize("fp-contract=off")))
uint32_t __wrap_func_00547380(GF_ARGS) {
    uint32_t v0 = 0;
    const uint32_t s2 = a0, s1 = a1;
    if (!*(volatile int8_t *)(uintptr_t)0x008A4660u) {
        for (uint32_t k = 0; k < 0x80; k += 16) memcpy((void *)(uintptr_t)(0x00819500u + k), (const void *)(uintptr_t)(0x00819400u + k), 16);
        *(volatile int8_t *)(uintptr_t)0x008A4660u = 1;
    }
    if (!*(volatile int8_t *)(uintptr_t)0x008A4668u) {
        for (uint32_t k = 0; k < 0x80; k += 16) memcpy((void *)(uintptr_t)(0x00819580u + k), (const void *)(uintptr_t)(0x00819480u + k), 16);
        *(volatile int8_t *)(uintptr_t)0x008A4668u = 1;
    }
    float acc[8], p[8] = { 0 }, x = 0;
    const float d0 = F32M(s2);
    for (int j = 0; j < 8; j++) acc[j] = d0;
    for (uint32_t r = 1; r < 8; r++) {
        F32M(s2) = acc[0];
        float A[4], B[4];
        memcpy(A, (const void *)(uintptr_t)(0x00819510u + 16 * (r - 1)), 16);
        memcpy(B, (const void *)(uintptr_t)(0x00819590u + 16 * (r - 1)), 16);
        x = F32M(s2 + 4 * r);
        for (int j = 0; j < 4; j++) { p[j] = x * A[j]; p[4 + j] = x * B[j]; }
        for (int j = 0; j < 8; j++) acc[j] = acc[j] + p[j];
    }
    for (int j = 0; j < 8; j++) F32M(s2 + 4 * j) = acc[j];
    if (s1 < 9) return v0;
    for (uint32_t s = 8; s < s1; s <<= 1) {
        const uint32_t hi = s2 + 4 * s;
        for (uint32_t i = 1; i < s; i++) F32M(s2 + 4 * i) = F32M(s2 + 4 * i) + -0.25f * (F32M(hi + 4 * i - 4) + F32M(hi + 4 * i));
        F32M(s2) = F32M(s2) + -0.5f * F32M(hi);
        for (uint32_t i = 0; i + 1 < s; i++) F32M(hi + 4 * i) = F32M(hi + 4 * i) + 0.5f * (F32M(s2 + 4 * i) + F32M(s2 + 4 * i + 4));
        F32M(hi + 4 * s - 4) = F32M(hi + 4 * s - 4) + 1.0f * F32M(s2 + 4 * s - 4);
        v0 = func_005470A0(s2, s2, s << 1, s - 9, s - 1, 0, s2 + 0x20, 0x00819600u, p[3], p[2], p[1], p[0], x, f17, f18, f19);
    }
    return v0;
}

/* CSD scene update walk (decomp src/gameplay/s70_func_0028C0A0.cpp, s70_func_0028C150.cpp, m02_func_0028C200.cpp; all
 * paged code), fused: func_0028C0A0 (scene, b, c, d): func_0028CC20 (texlist ()); per layer i < scene+0x24 (re-read):
 * l = scene+0x28 word + 16 i, m = d+4 word + 16 i; per cast j < l+0 (re-read): cast = (l+4 word)[j], node = m+4 word
 * + 0x144 j: when cast+8 (on) and !node+0x20 (busy) and node+0x140 (ready): kind cast+4 == 1 -> func_0028C2D0 (scene,
 * cast, b, node), 2 -> func_0028C400 (scene, cast, b, c, node); then func_0028CC60 (texlist ()), whose result is v0.
 * texlist () is func_0028C810, a function-local static getter (w4_local_static_getter instance 6): guard byte
 * D_00873160 set -> D_00881350, else its first-use construction (the decomp). Its other callers (28C620 / 28C2D0 /
 * 28C400, 0.18 ms/frame in the getter) take the same resident fast path through the wrap. g67 DR PROF: 0028C200 0.23
 * ms/frame, 0028C150 0.10, 0028C0A0 0.07, 0028C810 0.18. */
uint32_t __real_func_0028C810(void);
static inline uint32_t gf_csd_texlist(void) {
    return *(volatile int8_t *)(uintptr_t)0x00873160u ? 0x00881350u : __real_func_0028C810();
}
uint32_t __wrap_func_0028C810(void) { return gf_csd_texlist(); }
uint32_t func_0028CC20(uint32_t);
uint32_t func_0028CC60(uint32_t);
uint32_t func_0028C2D0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_0028C400(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t __wrap_func_0028C0A0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    func_0028CC20(gf_csd_texlist());
    for (int32_t i = 0; i < (int32_t)S32(a0 + 0x24); i++) {
        const uint32_t l = S32(a0 + 0x28) + 16 * i, m = S32(a3 + 4) + 16 * i;
        for (int32_t j = 0; j < (int32_t)S32(l); j++) {
            const uint32_t node = S32(m + 4) + 0x144 * j;
            __builtin_prefetch((const void *)(uintptr_t)(node + 0x144 + 0x20));   /* the next node: ~650 an update, most idle */
            if (S32(node + 0x20)) continue;   /* the node's own words first: 6 of 7 end here, its cast is another miss */
            const uint32_t cast = S32(S32(l + 4) + 4 * j);
            if (!S32(cast + 8) || !S32(node + 0x140)) continue;
            const uint32_t kind = S32(cast + 4);
            if (kind == 2) func_0028C400(a0, cast, a1, a2, node);
            else if (kind == 1) func_0028C2D0(a0, cast, a1, node);
        }
    }
    return func_0028CC60(gf_csd_texlist());
}

/* func_00537B60 (ctx, p): packet close of the current DMA chain (bin2asm unit; called per packet by the draw code). p
 * zero-padded to 16 B; the chain c = ctx + 0x20 + (ctx+4 u16) * 64 gets qwc = ((p & 0x0FFFFFFF) - c+0x10 word) >> 4;
 * qwc 0: nothing (v0 0). ctx+0x10 bit 0 clear: a REF tag {qwc, 0x3000, start, c+0x28 word, 0x51000000 | qwc} at the
 * c+4 tag pointer and c+0x28 = 0; set: (bit 1 set: an extra 0x17000000 qword at p, qwc + 1) a tag {qwc, 0x3000,
 * c+0x10 word, c+0x28 word, 0}; tag pointer += 16, tag count (+0x1C) + 1; then the byte cursor c+0xC advances by
 * qwc * 16 rounded up to 64 B (c+0x20 += the rounded size) and ctx+0 bit 7 calls func_00537AE0 (ctx, new c+0x20, size),
 * whose result is v0. Same loads / stores in the same order (the translation's 64-bit p & 0x0FFFFFFF as a mask).
 * g75 W10 DR: 0.26 ms/frame. */
uint32_t func_00537AE0(uint32_t, uint32_t, uint32_t);
uint32_t __wrap_func_00537B60(uint32_t a0, uint32_t a1) {
    while (a1 & 15) { S32(a1) = 0; a1 += 4; }
    const uint32_t c = a0 + ((uint32_t)S16(a0 + 4) << 6), t0f = S32(a0 + 0x10), t1 = S32(c + 0x30);
    uint32_t n = ((a1 & 0x0FFFFFFFu) - t1) >> 4;
    if (!n) return 0;
    const uint32_t v1 = c + 0x20, tg = S32(v1 + 4);
    if (t0f & 1) {
        if (t0f & 2) { n++; S32(a1) = 0x17000000u; S32(a1 + 4) = 0; S32(a1 + 8) = 0; S32(a1 + 0xC) = 0; }
        S32(tg) = 0x30000000u | (n & 0xFFFF); S32(tg + 4) = t1; S32(tg + 8) = S32(v1 + 0x28); S32(tg + 0xC) = 0;
    } else {
        S32(tg) = 0x30000000u | (n & 0xFFFF); S32(tg + 4) = t1; S32(tg + 8) = S32(v1 + 0x28); S32(tg + 0xC) = n | 0x51000000u;
        S32(v1 + 0x28) = 0;
    }
    S32(v1 + 4) = tg + 16;
    __builtin_prefetch((const void *)(uintptr_t)(tg + 32));   /* the tags are written in rows */
    S32(v1 + 0x1C) = S32(v1 + 0x1C) + 1;
    const uint32_t cur = S32(v1 + 0xC), al = (cur + (n << 4) + 0x3F) & ~0x3Fu, sz = al - cur;
    S32(v1 + 0xC) = al;
    const uint32_t tot = S32(v1 + 0x20) + sz;
    S32(v1 + 0x20) = tot;
    if (S32(a0) & 0x80) return func_00537AE0(a0, tot, sz);
    return 0;
}

/* func_00525A30 (mode, pts, n, z): GS point / sprite packet at the cursor D_00873DD0 (bin2asm unit). z < 0: func_00536A40
 * (the 32 B camera block) and, unless D_00873CD0, z = 1 / z (EE division); Z = u32 (0 + cam[6] + -z * cam[2]) << 4,
 * else Z = (u32 (255 z) + 0xFFFF00) << 4 (u32 = the translation's cvt.w.s with the 2^31 split). mode 1 / 0: PRIM =
 * D_00873DB8 u64 | 4 / 3, else return. D_00873DB0 == 1: GIF tag {NLOOP n (sign-extended), PRE, PRIM, NREG 2; 0x41}, per
 * point (x, y, rgba; 12 B) the qwords {r, g, b, (a + 1) >> 1} {u32 x', u32 y', Z, 0}; else tag {.., NREG 3; 0x412} and
 * per point (x, y, rgba, s, t; 20 B) {s, t, 1.0, -} {(r + 1) >> 1 .. (a + 1) >> 1} {x', y', Z, 0}, where x' = 0 +
 * D_0089C7B0 + x * D_0089C7B4 (y: 0x89C7B8 / BC). The tag address goes to D_00873DD4. Same loads / stores in the same
 * order as the translation (the cursor re-read before every store), fp-contract off. v0: func_00536A40's, else 0.
 * g75 W10 DR PROF: 0.27 ms/frame. */
#define GP_CUR 0x00873DD0u
uint32_t func_00536A40(uint32_t);
__attribute__((optimize("fp-contract=off")))
static inline float gf_ee_divf(float a, float b) {   /* mips2c dc_ee_divf: EE division (+-Fmax for a zero / denormal divisor, saturated) */
    const uint32_t ub = gf_fbits(b);
    float q;
    if (!(ub & 0x7F800000u)) { const uint32_t u = ((gf_fbits(a) ^ ub) & 0x80000000u) | 0x7F7FFFFFu; memcpy(&q, &u, 4); return q; }
    q = a / b;
    const uint32_t u = gf_fbits(q);
    if ((u & 0x7F800000u) == 0x7F800000u) { const uint32_t s = (u & 0x80000000u) | 0x7F7FFFFFu; memcpy(&q, &s, 4); }
    return q;
}
__attribute__((optimize("fp-contract=off")))
static inline uint32_t gf_cvt_u(float f) {
    const float c = 2147483648.0f;
    if (c <= f) { const float d = f - c; return (uint32_t)(int32_t)d | 0x80000000u; }
    return (uint32_t)(int32_t)f;
}
__attribute__((optimize("fp-contract=off")))
uint32_t __wrap_func_00525A30(uint32_t a0, uint32_t a1, uint32_t a2, float f12) {
    static uint32_t cam[8] __attribute__((aligned(16)));
    uint32_t v0 = 0, z;
    float f20 = f12;
    const uint64_t s2 = *(volatile uint64_t *)(uintptr_t)0x00873DB8u;
    if (f20 < 0.0f) {
        v0 = func_00536A40((uint32_t)(uintptr_t)cam);
        if (!S32(0x00873CD0u)) f20 = gf_ee_divf(1.0f, f20);
        float c6, c2;
        memcpy(&c6, &cam[6], 4); memcpy(&c2, &cam[2], 4);
        const float f4 = -f20, acc = 0.0f + c6;
        z = gf_cvt_u(acc + f4 * c2) << 4;
    } else {
        z = (gf_cvt_u(255.0f * f20) + 0x00FFFF00u) << 4;
    }
    uint64_t prim;
    if (a0 == 1) prim = s2 | 4; else if (a0 == 0) prim = s2 | 3; else return v0;
    const uint64_t nl = (uint64_t)(int64_t)(int32_t)a2;
    const uint32_t tg = S32(GP_CUR);
    /* the packet, the points and the words read here never overlap: cursor and transform stay in registers */
    const float ox = 0.0f + F32M(0x0089C7B0u), sx = F32M(0x0089C7B4u), oy = 0.0f + F32M(0x0089C7B8u), sy = F32M(0x0089C7BCu);
    uint32_t t0 = tg + 16, last = 0, c0 = 0, c1 = 0, c2 = 0, c3 = 0;   /* c0..c3: colour words of `last` */
    S32(0x00873DD4u) = tg;
    if (S32(0x00873DB0u) == 1) {
        *(volatile uint64_t *)(uintptr_t)tg = nl | (0x4000ull << 32) | (prim << 47) | (0x20000000ull << 32);
        *(volatile uint64_t *)(uintptr_t)(tg + 8) = 0x41;
        for (int32_t i = 0; i < (int32_t)a2; i++, a1 += 12, t0 += 32) {
            const uint32_t c = S32(a1 + 8);
            if (c != last) { last = c; c0 = c >> 24; c1 = (c >> 16) & 0xFF; c2 = (c >> 8) & 0xFF; c3 = c & 0xFF; }
            const uint32_t x = gf_cvt_u(ox + F32M(a1) * sx), y = gf_cvt_u(oy + F32M(a1 + 4) * sy);
            S32(t0) = c0; S32(t0 + 4) = c1; S32(t0 + 8) = c2; S32(t0 + 12) = (c3 + 1) >> 1;
            S32(t0 + 16) = x; S32(t0 + 20) = y; S32(t0 + 24) = z; S32(t0 + 28) = 0;
        }
    } else {
        *(volatile uint64_t *)(uintptr_t)tg = nl | (0x4000ull << 32) | (prim << 47) | (0x30000000ull << 32);
        *(volatile uint64_t *)(uintptr_t)(tg + 8) = 0x412;
        for (int32_t i = 0; i < (int32_t)a2; i++, a1 += 20, t0 += 48) {
            __builtin_prefetch((const void *)(uintptr_t)(t0 + 48));   /* the two lines the next point is written to */
            const uint32_t c = S32(a1 + 8), s = S32(a1 + 12), t = S32(a1 + 16);
            if (c != last) {
                last = c;
                c0 = ((c >> 24) + 1) >> 1; c1 = (((c >> 16) & 0xFF) + 1) >> 1; c2 = (((c >> 8) & 0xFF) + 1) >> 1; c3 = ((c & 0xFF) + 1) >> 1;
            }
            const uint32_t x = gf_cvt_u(ox + F32M(a1) * sx), y = gf_cvt_u(oy + F32M(a1 + 4) * sy);
            __builtin_prefetch((const void *)(uintptr_t)(t0 + 80));
            S32(t0) = s; S32(t0 + 4) = t; S32(t0 + 8) = 0x3F800000u;
            S32(t0 + 16) = c0; S32(t0 + 20) = c1; S32(t0 + 24) = c2; S32(t0 + 28) = c3;
            S32(t0 + 32) = x; S32(t0 + 36) = y; S32(t0 + 40) = z; S32(t0 + 44) = 0;
        }
    }
    S32(GP_CUR) = t0;
    return v0;
}

/* CIdPostOffice switch-box update, decomp func_00363200 (t, pos, office) (src/gameplay/t98_func_00363200.cpp) with its
 * helpers inlined: 0x363560 (t92: sphere test (py-y)^2 + (px-x)^2 + (pz-z)^2 > r, then 0x3636C0 (s32: pos to box space,
 * row sums (a0 x + a1 y) + a2 z, then + t), the box test against +-h and t = (lx + hx) / (2 hx) clamped to [0, 1]
 * into q->b), 0x3634A0 / 0x3634E0 / 0x363520 (s166 / w20: bit i of the set at t+0xC). Boxes are 0x68 B from t+8, out
 * pairs 8 B from t+0x1C, count t+4 -> +8 (re-read per box); per box: hit -> cnt[id]++ (s8), and t+0x20 == 0 -> q->a =
 * hit. Then for i < 128: the bit is read; cnt[i] > 0: clear bit -> CIdPostOffice_NotifySwitchId (office, 1, i) when
 * office, set the bit; r++. Else a set bit -> notify (office, 0, i), clear it. t+0x20 == 1 -> func_00363490 (t).
 * Returns r. Semantics of the current decomp build: the same comparisons (NaN as the decomp's C), IEEE division,
 * fp-contract off, the bit re-read in each set / clear after the notify. g67 DR PROF: 363200 0.21 ms/frame, its
 * helpers 0.16 at night. */
void CIdPostOffice_NotifySwitchId(uint32_t, int32_t, int32_t);
void func_00363490(uint32_t);
/* Boxes near the point. The stage display has two such tables (+0x84C, +0x870) over one box file, which nobody writes (setup 0x363030, two calls in
 * 0x10E680, wrapped below: a new file starts from nothing). A scan lists the boxes for which d^2 > 2 (r + M^2) is false; the others lie farther
 * than sqrt(r) + M, so none of them passes the sphere test before the point has moved by M: until then only the listed ones are tested. More than
 * PO_MAX listed: M = 32 instead of 128, then the plain loop for a while. The pairs' first words (written when t+0x20 is 0) are 0 but for the last
 * such call's hits, which po.t[] keeps for each table (0x3631C0 only writes 0 there). */
enum { PO_MAX = 32, PO_HIT = 6 };
static struct {
    uint32_t e, n, near, rest;
    float p[3], m2;
    uint16_t id[PO_MAX];
    struct { uint32_t t, q, nh; uint16_t h[PO_HIT]; } t[2];
} po;
static __attribute__((noinline, optimize("fp-contract=off"))) int po_scan(uint32_t e0, uint32_t n, uint32_t a) {
    const float x = F32M(a), y = F32M(a + 4), z = F32M(a + 8);
    po.e = 0;
    if (po.rest) { po.rest--; return 0; }
    for (float m2 = 16384.0f; m2 > 1000.0f; m2 *= 0.0625f) {
        uint32_t k = 0, i = 0, e = e0;
        for (; i < n; i++, e += 0x68) {
            __builtin_prefetch((const void *)(uintptr_t)(e + 0x68 + 8));
            const float dx = F32M(e + 8) - x, dy = F32M(e + 0xC) - y, dz = F32M(e + 0x10) - z;
            if (dx * dx + dy * dy + dz * dz > 2.0001f * (F32M(e + 0x14) + m2)) continue;
            if (k == PO_MAX) break;
            po.id[k++] = (uint16_t)i;
        }
        if (i < n) continue;
        po.e = e0; po.n = n; po.near = k; po.m2 = m2 * 0.9999f;
        po.p[0] = x; po.p[1] = y; po.p[2] = z;
        return 1;
    }
    po.rest = 16;
    return 0;
}
uint32_t __real_func_00363030(uint32_t t, uint32_t a, uint32_t n);
uint32_t __wrap_func_00363030(uint32_t t, uint32_t a, uint32_t n) {
    memset(&po, 0, sizeof po);
    return __real_func_00363030(t, a, n);
}
/* one box: 0x363560 with 0x3636C0 */
__attribute__((optimize("fp-contract=off")))
static inline uint32_t po_box(uint32_t e, uint32_t q, uint32_t a) {
    const float dx = F32M(e + 8) - F32M(a), dy = F32M(e + 0xC) - F32M(a + 4), dz = F32M(e + 0x10) - F32M(a + 8);
    if (dx * dx + dy * dy + dz * dz > F32M(e + 0x14)) return 0;
    float l[3];
    for (int k = 0; k < 3; k++)
        l[k] = F32M(e + 0x58 + 4 * k) + (F32M(e + 0x28 + 4 * k) * F32M(a) + F32M(e + 0x38 + 4 * k) * F32M(a + 4) +
                                         F32M(e + 0x48 + 4 * k) * F32M(a + 8));
    const float hx = F32M(e + 0x18), hy = F32M(e + 0x1C), hz = F32M(e + 0x20);
    if (l[0] < -hx || hx < l[0] || l[1] < -hy || hy < l[1] || l[2] < -hz || hz < l[2]) return 0;
    const float tt = (l[0] + hx) / (2.0f * hx);
    F32M(q + 4) = tt;
    if (tt < 0.0f) F32M(q + 4) = 0.0f;
    else if (tt > 1.0f) F32M(q + 4) = 1.0f;
    return 1;
}
__attribute__((optimize("fp-contract=off")))
int32_t __wrap_func_00363200(uint32_t t, uint32_t a, uint32_t b) {
    union { int8_t b[0x80]; uint32_t w[0x20]; } cu;
    int8_t *const cnt = cu.b;
    memset(&cu, 0, sizeof cu);
    const uint32_t e = S32(t + 8), q = S32(t + 0x1C), n = S32(S32(t + 4) + 8), wr = S32(t + 0x20) == 0;
    int32_t r = 0;
    const float mx = F32M(a) - po.p[0], my = F32M(a + 4) - po.p[1], mz = F32M(a + 8) - po.p[2];
    const int s = po.t[0].t == t ? 0 : po.t[1].t == t ? 1 : -1;
    int use = (int32_t)n > 0 && n < 0x10000u && (!wr || (s >= 0 && po.t[s].q == q && po.t[s].nh <= PO_HIT));
    if (use && !(po.e == e && po.n == n && mx * mx + my * my + mz * mz < po.m2)) use = po_scan(e, n, a);
    const int d = s >= 0 ? s : po.t[0].t != 0;
    uint32_t nh = 0;
    if (use) {
        if (wr) for (uint32_t k = 0; k < po.t[d].nh; k++) S32(q + 8 * po.t[d].h[k]) = 0;
        for (uint32_t k = 0; k < po.near; k++) {
            const uint32_t i = po.id[k], ei = e + 0x68 * i, qi = q + 8 * i;
            if (!po_box(ei, qi, a)) continue;
            cnt[(int16_t)S16(ei + 2)]++;
            if (wr) { S32(qi) = 1; if (nh < PO_HIT) po.t[d].h[nh] = (uint16_t)i; nh++; }
        }
    } else {
        for (int32_t i = 0; i < (int32_t)n; i++) {
            const uint32_t ei = e + 0x68 * (uint32_t)i, qi = q + 8 * (uint32_t)i;
            __builtin_prefetch((const void *)(uintptr_t)(ei + 0x68 + 8));   /* next box: most fail the sphere test at once */
            const uint32_t v = po_box(ei, qi, a);
            if (v) cnt[(int16_t)S16(ei + 2)]++;
            if (wr) { S32(qi) = v; if (v) { if (nh < PO_HIT) po.t[d].h[nh] = (uint16_t)i; nh++; } }
        }
    }
    if (wr) { po.t[d].t = t; po.t[d].q = q; po.t[d].nh = nh; }
    for (int32_t i = 0; i < 0x80; i++) {
        const uint32_t w = t + 0xC + 4 * (i >> 5), m = 1u << (i & 31);
        if (!(i & 31) && !S32(w)) {   /* 32 ids with no bit set and no hit: nothing to do for any of them */
            const uint32_t *c = cu.w + (i >> 2);
            if (!(c[0] | c[1] | c[2] | c[3] | c[4] | c[5] | c[6] | c[7])) { i += 31; continue; }
        }
        const int st = (S32(w) & m) != 0;
        if (cnt[i] > 0) {
            if (st == 0) {
                if (b) CIdPostOffice_NotifySwitchId(b, 1, i);
                S32(w) = S32(w) | m;
            }
            r++;
        } else if (st == 1) {
            if (b) CIdPostOffice_NotifySwitchId(b, 0, i);
            S32(w) = S32(w) & ~m;
        }
    }
    if (S32(t + 0x20) == 1) func_00363490(t);
    return r;
}
/* func_001F9760 (dst, src): 3-word copy (w4_vec3_copy instance 0; the decomp's struct assignment compiles to a
 * __movmemSI12_i4 call). Word by word, each load then its store, as the original MIPS (lwc1 / swc1 pairs), so
 * overlapping copies match it.
 * 876 callers; g75 DR PROF 0.14 ms/frame + movmem. */
void __wrap_func_001F9760(uint32_t d, uint32_t s) {
    S32(d) = S32(s);
    S32(d + 4) = S32(s + 4);
    S32(d + 8) = S32(s + 8);
}

/* func_00587280 (this, handle, i): hkpWorldRayCaster::addBroadPhaseHandle (bin2asm unit; 0x611EC0 calls it per
 * broadphase candidate). collidable c = handle + (s8) handle[5]; shape = c[0]; out o = this[0xC] + this[0x10] * i;
 * shape 0: return o[1]. Filter this[8], ray input in = this[4] + 48 i: filter vtable +0xC (hkBool by hidden pointer;
 * (ret, filter, in, c)). The game's CCollisionFilter slot word 0x1F3360 (thunk this - 0x14 -> 0x1F3260: ret =
 * func_001EF830 (filter - 0x14, in[0x24], c[0x1C])) is called natively; any other filter takes the translated
 * computed call (wide resolve with a1's upper half, as the translation). Byte 0: return o[1]. Else, transform t =
 * c[8]: this+0x20 = R (this[4] point - t+0x30), this+0x30 = R (in+0x10 point - t+0x30), each row (dx r0 + dy r1) + dz r2
 * with every product and sum rounded (EE MUL / ADDA / MADD as the translation), +0x2C / +0x3C = 0, +0x40 = in[0x24];
 * then shape vtable +0x18 (shape, this + 0x20, c, o) computed. Returns o[1] read after the calls. t0-t3 / f12-f19
 * pass through as the translation's. g67: 587280 0.15 DR / 0.27 night ms/frame + 1F3360 / 1F3260 thunks 0.07-0.1. */
static gf_ic_t gf_ic_rf, gf_ic_rc;
static volatile uint8_t gf_rc_ret[16] __attribute__((aligned(16)));   /* the filter's hkBool (translated filters) */
__attribute__((optimize("fp-contract=off")))
static inline void gf_rc_point(uint32_t d, uint32_t p, uint32_t t) {
    const float dx = F32M(p) - F32M(t + 0x30), dy = F32M(p + 4) - F32M(t + 0x34), dz = F32M(p + 8) - F32M(t + 0x38);
    for (uint32_t r = 0; r < 3; r++) {
        const float x = dx * F32M(t + 0x10 * r), y = dy * F32M(t + 0x10 * r + 4);
        const float acc = x + y;
        F32M(d + 4 * r) = acc + dz * F32M(t + 0x10 * r + 8);
    }
    S32(d + 0xC) = 0;
}
/* the shape's ray cast: both points into the shape's space, then shape vtable +0x18 */
static inline __attribute__((always_inline)) void gf_rc_cast(uint32_t a0, uint32_t c, uint32_t in, uint32_t o, uint32_t t0, uint32_t t1, uint32_t t2,
                                                             uint32_t t3, float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19) {
    uint32_t frame[4] = { 0, 0, 0, 0 };
    const uint32_t shape = S32(c), t = S32(c + 8);
    gf_rc_point(a0 + 0x20, S32(a0 + 4), t);
    gf_rc_point(a0 + 0x30, in + 0x10, t);
    S32(a0 + 0x40) = S32(in + 0x24);
    const uint32_t js = S32(S32(shape) + 0x18);
    dc_mips_argsp = (uint32_t)(uintptr_t)frame;
    gf_ic(&gf_ic_rc, js)(shape, a0 + 0x20, c, o, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
}
__attribute__((optimize("fp-contract=off")))
float __wrap_func_00587280(GF_ARGS) {
    const uint32_t c = a1 + (uint32_t)(int32_t)S8(a1 + 5), shape = S32(c);
    const uint32_t o = S32(a0 + 0xC) + S32(a0 + 0x10) * a2;
    if (shape) {
        const uint32_t flt = S32(a0 + 8), in = S32(a0 + 4) + a2 * 48, jt = S32(S32(flt) + 0xC);
        uint32_t frame[4] = { 0, 0, 0, 0 };
        int8_t hit;
        if (GF_IS(jt, func_001F3360, 0x001F3360u)) {
            hit = (int8_t)(uint8_t)__wrap_func_001EF830(flt - 0x14, S32(in + 0x24), S32(c + 0x1C));
        } else {
            dc_mips_argsp = (uint32_t)(uintptr_t)frame;
            gf_ic_w(&gf_ic_rf, jt, (uint32_t)((int32_t)flt >> 31))((uint32_t)(uintptr_t)gf_rc_ret, flt, in, c, t0, t1, t2, t3, f12, f13, f14,
                                                                  f15, f16, f17, f18, f19);
            hit = (int8_t)gf_rc_ret[0];
        }
        if (hit) gf_rc_cast(a0, c, in, o, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
    }
    return F32M(o + 4);
}

/* func_00611EC0 (sweep, in, collectors, stride): hkp3AxisSweep::castRay (bin2asm unit; DR 0.76 ms/frame self in g75).
 * in: from (+0..0xC), ray count +0x10, "to" points base +0x14 / stride +0x18 (lq: aligned down to 16 B), optional axis
 * lists +0x1C (else sweep+0xAC; per axis {endpoints, n} 12 B, endpoint {u16 value, u16 object}). The from point is
 * offset (sweep+0x40) and scaled (+0x60), clamped (min [0x7792A0..], then max [0x826F00..]), biased ([0x826ED0..]) and
 * quantised (float bits >> 7). A byte per object (sweep+0xA4 bytes from the frame allocator D_00872F58) collects the
 * three axis overlaps of the from point (masks 0x11 / 0x22 / 0x44: endpoints at or below the quantised value, walked
 * from whichever list end is nearer); objects whose byte is 0x77 (word scan (w + 0x01010101) & 0x08080808, 3 words
 * at a time) and whose handle (+0xC of the 16 B object at sweep+0xA0) has bit 0 clear go to every ray's collector
 * (vtable +0xC: (collector, handle, ray) -> fraction; per-ray min kept in a frame-allocated array preset to 1.0).
 * Then per ray (fraction f20): a 3D DDA over the endpoint lists (per axis: step 1 / (scale dir) by EE division, or a
 * parallel axis: step 0, offset -2), toggling the high nibble mask 1 << (axis + 4) at each crossed endpoint and
 * calling the collector for objects whose byte reaches 0x70+ (object 0 = the list end: that axis stops at t 2.0),
 * keeping the smaller fraction; between rays each byte's high nibble is reset from its low one (here: only the bytes
 * the ray toggled). The arrays are popped back to the frame allocator
 * (vtable +0x20 when a block empties). Same calls in the same order as the translation, float operations as its plain
 * C (fp-contract off, EE division); a3 / t0-t3 / f12-f19 at the collector calls are passed as 0: a collector reads
 * (collector, handle, ray). v0: the last allocator call's.
 * With the game's own collector (0x587280) and filter (0x1F3360) the collector's work is done here (sw_cand): the ray's
 * layer row is looked up once a ray, a candidate the filter refuses costs one key-table line and no call. The walk
 * keeps its three times and endpoints in registers; a crossed endpoint is undone by the same toggle. */
/* cache line prefetch kept in program order (SH-4: among the step's other memory accesses, not before them) */
#if defined(__sh__)
#define GF_PREF(a) __asm__ volatile("pref @%0" : : "r"((uintptr_t)(a)) : "memory")
#else
#define GF_PREF(a) __builtin_prefetch((const void *)(uintptr_t)(a))
#endif
#define SW_ALLOC 0x00872F58u
static gf_ic_t gf_ic_swc;
typedef float (*gf_fn_f)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t,
                         float, float, float, float, float, float, float, float);
void *mips_resolve(uint32_t);
void *mips_resolve_w(uint32_t, uint32_t, uint32_t, uint32_t);
static uint32_t gf_sw_alloc(uint32_t size, uint32_t *v0) {   /* frame allocator push (vtable +0x1C on overflow) */
    const uint32_t a = S32(SW_ALLOC), cur = S32(a + 0xC), end = S32(a + 0x18), nc = cur + size;
    if (!(end < nc)) { S32(a + 0xC) = nc; return cur; }
    uint32_t frame[4] = { 0, 0, 0, 0 };
    dc_mips_argsp = (uint32_t)(uintptr_t)frame;
    *v0 = ((gf_fn)mips_resolve(S32(S32(a) + 0x1C)))(a, size, nc, cur, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    return *v0;
}
static void gf_sw_free(uint32_t p, uint32_t *v0) {   /* frame allocator pop (vtable +0x20 when the block empties) */
    const uint32_t a = S32(SW_ALLOC);
    S32(a + 0xC) = p;
    if (p != S32(a + 0x14)) return;
    uint32_t frame[4] = { 0, 0, 0, 0 };
    dc_mips_argsp = (uint32_t)(uintptr_t)frame;
    *v0 = ((gf_fn)mips_resolve_w(S32(S32(a) + 0x20), 0, 0, 0))(a, p, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
static float gf_sw_call(uint32_t col, uint32_t h, uint32_t ray) {
    uint32_t frame[4] = { 0, 0, 0, 0 };
    dc_mips_argsp = (uint32_t)(uintptr_t)frame;
    const uint32_t jt = S32(S32(col) + 0xC);
    return ((gf_fn_f)gf_ic_w(&gf_ic_swc, jt, (uint32_t)((int32_t)h >> 31)))(col, h, ray, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
/* the next byte word at or after s0 (below end) with a byte that may be 0x77: (w + 0x01010101) & 0x08080808, as the
 * original's scan; its own function so the scan runs in registers */
static __attribute__((noinline)) uint32_t gf_sw_next(uint32_t s0, const uint32_t end) {
    uint32_t k = 0x01010101u, m = 0x08080808u;
    __asm__("" : "+r"(k), "+r"(m));   /* both in registers for the loop (not reloaded from the literal pool per word) */
    while (s0 < end && !((S32(s0) + k) & m)) s0 += 4;
    return s0;
}
/* The start point's object bytes are kept from cast to cast: 11-13 casts an update come in a row, from points close
 * together, with no change of the endpoint lists between them. A cast walks only the endpoints between the last start
 * point and its own (each object has two endpoints an axis, so the bytes are the same from either end). dc_sw_key = the
 * sweep they belong to; every function that writes the lists clears it (func_006093C0, func_0060A860, and dc_proxy.c
 * PX_EDIT: the rest of the broadphase's vtable and its constructor). */
#define SW_KEEP 2048
uint32_t dc_sw_key;
#define SW_IN 40   /* objects that hold the start point, in id order (more: nin = ~0 and the bytes are scanned) */
static struct { uint32_t n, d, busy, q[3], ep[3], nin; uint16_t in[SW_IN]; } sw_last;
static uint32_t sw_box;   /* func_001F2890's box for these lists: 0 none, 1 there, 2 not to be had */
static uint8_t sw_bytes[SW_KEEP] __attribute__((aligned(32)));
typedef float __attribute__((may_alias)) sw_f32;
#define SWF(a) (*(sw_f32 *)(uintptr_t)(a))
uint32_t func_00587280(GF_ARGS);
/* one ray's candidates: o = the ray's result, d / n / p = the key table and the row of the ray's layer (p 0: another
 * collector or filter, called as it is; p 1: the layer that hits nothing) */
typedef struct { uint32_t col, ray, o, in, d, n, p; } sw_cand_t;
static void sw_cand_set(sw_cand_t *s, uint32_t col, uint32_t r) {
    s->col = col; s->ray = r; s->p = 0;
    const uint32_t jc = S32(S32(col) + 0xC);
    if (!GF_IS(jc, func_00587280, 0x00587280u)) return;
    const uint32_t flt = S32(col + 8);
    if (!flt) return;
    const uint32_t jf = S32(S32(flt) + 0xC);
    if (!GF_IS(jf, func_001F3360, 0x001F3360u)) return;
    const uint32_t t = GF_U32(KT_TABLE);
    s->in = S32(col + 4) + r * 48; s->o = S32(col + 0xC) + S32(col + 0x10) * r;
    s->n = GF_U32(t + 4); s->d = GF_U32(t + 8);
    const uint32_t lay = S32(s->in + 0x24);
    s->p = lay == 1 ? 1 : lay < s->n ? s->d + (lay << 5) : 0;
}
/* 0x587280 with 0x1EF830 in place: the fraction after candidate h */
__attribute__((optimize("fp-contract=off")))
static __attribute__((noinline)) float sw_cand(const sw_cand_t *s, uint32_t h) {
    if (s->p) {
        const uint32_t c = h + (uint32_t)(int32_t)S8(h + 5);
        if (!S32(c) || s->p == 1) return SWF(s->o + 4);
        const uint32_t b = S32(c + 0x1C);
        if (b == 1) return SWF(s->o + 4);
        if (b < s->n) {
            const uint32_t *p = (const uint32_t *)(uintptr_t)s->p, *q = (const uint32_t *)(uintptr_t)(s->d + (b << 5));
            if ((p[4] & q[0]) | (p[5] & q[1]) | (p[6] & q[2]) | (p[7] & q[3]) | (q[4] & p[0]) | (q[5] & p[1]) | (q[6] & p[2]) | (q[7] & p[3]))
                gf_rc_cast(s->col, c, s->in, s->o, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            return F32M(s->o + 4);
        }
    }
    return gf_sw_call(s->col, h, s->ray);
}
/* object h holds the start point: a candidate of every ray */
static __attribute__((noinline)) void sw_inside(sw_cand_t *s, uint32_t h, uint32_t col, uint32_t cstride, uint32_t fr, uint32_t nr) {
    if (h & 1) return;
    for (uint32_t r = 0; r < nr; r++, col += cstride) {
        if (s->col != col || s->ray != r) sw_cand_set(s, col, r);
        const float f = sw_cand(s, h), o = SWF(fr + 4 * r);
        SWF(fr + 4 * r) = o < f ? o : f;
    }
}
/* object id now holds the start point (in) or no longer does */
static __attribute__((noinline)) void sw_in_set(uint32_t id, uint32_t in) {
    uint32_t n = sw_last.nin, i = 0;
    uint16_t *l = sw_last.in;
    if (n > SW_IN) return;
    while (i < n && l[i] < id) i++;
    if (in) {
        if (n == SW_IN) { sw_last.nin = ~0u; return; }
        for (uint32_t k = n; k > i; k--) l[k] = l[k - 1];
        l[i] = (uint16_t)id; sw_last.nin = n + 1;
    } else {
        for (n--; i < n; i++) l[i] = l[i + 1];
        sw_last.nin = n;
    }
}
static inline __attribute__((always_inline)) void sw_mark(uint32_t bytes, uint32_t id, uint32_t mb) {
    const uint32_t v = U8M(bytes + id) ^ mb;
    U8M(bytes + id) = (uint8_t)v;
    if ((v | mb) == 0x77) sw_in_set(id, v & mb);   /* the other two axes hold it */
}
/* the walk's step on axis A: the endpoints of one key, then the time of the next key */
#define SW_AXIS(A) { \
        const uint32_t sa = (uint32_t)stp[A]; \
        for (;;) { \
            const uint32_t w = S32(e##A), id = w >> 16, v = U8M(bytes + id) ^ (0x10u << A); \
            U8M(bytes + id) = (uint8_t)v; \
            if (__builtin_expect(v >= 112, 0)) { \
                if (!id) { t##A = 2.0f; break; }   /* the list's end */ \
                const uint32_t h = S32(objs + (id << 4) + 0xC); \
                if (!(h & 1)) { const float f = sw_cand(&cd, h); if (!(f20 < f)) f20 = f; } \
            } \
            e##A += sa; \
            const uint32_t x = S32(e##A); \
            if ((x ^ w) & 0xFFFFu) { const float g = (float)(int32_t)(x & 0xFFFFu) * step[A]; t##A = g - off[A]; break; } \
        } \
        continue; }
__attribute__((optimize("fp-contract=off")))
uint32_t __wrap_func_00611EC0(GF_ARGS) {
    const uint32_t sw = a0, in = a1, cstride = a3, nr = S32(in + 0x10), objs = S32(sw + 0xA0);
    uint32_t col = a2, v0 = 0, qi[3];
    (void)t0; (void)t1; (void)t2; (void)t3; (void)f12; (void)f13; (void)f14; (void)f15; (void)f16; (void)f17; (void)f18; (void)f19;
    if (dc_px_on) dc_px_ray(a0, a1, a2);
    if (dc_sw_key == sw) for (uint32_t k = 0; k < 3; k++) GF_PREF(sw_last.ep[k]);
    for (uint32_t k = 0; k < 12; k += 4) {
        float q = SWF(in + k) + SWF(sw + 0x40 + k);
        q = q * SWF(sw + 0x60 + k);
        const float hi = SWF(0x007792A0u + k), lo = SWF(0x00826F00u + k);
        if (!(q < hi)) q = hi;
        if (q <= lo) q = lo;
        q = q + SWF(0x00826ED0u + k);
        qi[k >> 2] = (gf_fbits(q) >> 7) & 0xFFFFu;
    }
    /* object bytes */
    const uint32_t nobj = S32(sw + 0xA4), mem = gf_sw_alloc((nobj + 0x20) & ~0xFu, &v0);
    uint32_t ax = S32(in + 0x1C);
    const uint32_t keep = !ax && !sw_last.busy && nobj <= SW_KEEP - 0x20;   /* (busy: a cast out of a collector) */
    const uint32_t bytes = keep ? (uint32_t)(uintptr_t)sw_bytes : mem, end = bytes + (nobj & ~3u) + 4;
    if (!ax) ax = sw + 0xAC;
    uint32_t ep[3];
    if (keep && dc_sw_key == sw && sw_last.n == nobj && sw_last.d == S32(ax)) {
        for (uint32_t k = 0, mb = 0x11; k < 3; k++, mb <<= 1) {
            const uint32_t qv = qi[k], oq = sw_last.q[k];
            uint32_t e = sw_last.ep[k];
            if (qv > oq) {
                for (uint32_t w; !(qv < ((w = S32(e)) & 0xFFFFu)); e += 4) sw_mark(bytes, w >> 16, mb);
            } else if (qv < oq) {
                for (uint32_t w; qv < ((w = S32(e - 4)) & 0xFFFFu); e -= 4) sw_mark(bytes, w >> 16, mb);
            }
            ep[k] = e;
        }
    } else {
    if (keep) sw_box = 0;
    for (int32_t n = (int32_t)nobj >> 4, p = 0; n >= 0; n--, p += 16) {
        S32(bytes + p) = 0; S32(bytes + p + 4) = 0; S32(bytes + p + 8) = 0; S32(bytes + p + 12) = 0;
    }
    for (uint32_t k = 0, m = 0x11; k < 3; k++, m <<= 1, ax += 12) {
        const uint32_t n = S32(ax + 4), d = S32(ax), qv = qi[k], mb = m & 0xFF;
        uint32_t t1;
        if (qv < S16(d + 4 * ((int32_t)n >> 1))) {   /* forward from the first endpoint */
            const uint32_t lim = d + ((n - 4) << 2);
            t1 = d + 4;
            while (t1 < lim) {   /* four endpoints a step: the words read first, then the four byte toggles in order */
                const uint32_t w3 = S32(t1 + 12);
                if (qv < (w3 & 0xFFFFu)) break;
                const uint32_t w0 = S32(t1), w1 = S32(t1 + 4), w2 = S32(t1 + 8);
                U8M(bytes + (w0 >> 16)) ^= (uint8_t)mb; U8M(bytes + (w1 >> 16)) ^= (uint8_t)mb;
                GF_PREF(t1 + 64);
                U8M(bytes + (w2 >> 16)) ^= (uint8_t)mb; U8M(bytes + (w3 >> 16)) ^= (uint8_t)mb;
                t1 += 16;
            }
            while (!(qv < S16(t1))) { const uint32_t b = bytes + S16(t1 + 2); t1 += 4; U8M(b) = (uint8_t)(U8M(b) ^ mb); }
        } else {   /* backward from the last endpoint */
            const uint32_t lim = d + 16;
            t1 = d + ((n - 2) << 2);
            while (!(t1 < lim)) {   /* objects of the endpoints at t1, t1 - 4, t1 - 8, t1 - 12, in that order */
                const uint32_t w3 = S32(t1 - 12);
                if (!(qv < (w3 & 0xFFFFu))) break;
                const uint32_t w0 = S32(t1), w1 = S32(t1 - 4), w2 = S32(t1 - 8);
                U8M(bytes + (w0 >> 16)) ^= (uint8_t)mb; U8M(bytes + (w1 >> 16)) ^= (uint8_t)mb;
                GF_PREF(t1 - 64);
                U8M(bytes + (w2 >> 16)) ^= (uint8_t)mb; U8M(bytes + (w3 >> 16)) ^= (uint8_t)mb;
                t1 -= 16;
            }
            while (qv < S16(t1)) { const uint32_t b = bytes + S16(t1 + 2); t1 -= 4; U8M(b) = (uint8_t)(U8M(b) ^ mb); }
            t1 += 4;
        }
        ep[k] = t1;
    }
        if (keep) {
            uint32_t n = 0;
            for (uint32_t s0 = gf_sw_next(bytes, end); s0 < end && n <= SW_IN; s0 = gf_sw_next(s0 + 4, end))
                for (uint32_t j = 0; j < 4; j++) if (U8M(s0 + j) == 0x77) { if (n < SW_IN) sw_last.in[n] = (uint16_t)(s0 + j - bytes); n++; }
            sw_last.nin = n <= SW_IN ? n : ~0u;
        }
    }
    if (keep) {
        dc_sw_key = sw; sw_last.n = nobj; sw_last.d = S32(sw + 0xAC); sw_last.busy = 1;
        for (uint32_t k = 0; k < 3; k++) { sw_last.q[k] = qi[k]; sw_last.ep[k] = ep[k]; }
    }
    /* per-ray fractions */
    const uint32_t fr = gf_sw_alloc(((nr << 2) + 0x10) & ~0xFu, &v0);
    const uint32_t nc = (int32_t)nr > 0 ? nr : 0;
    for (uint32_t r = 0; r < nc; r++) S32(fr + 4 * r) = 0x3F800000u;
    /* objects that hold the start point, in id order */
    sw_cand_t cd;
    cd.col = 0; cd.ray = 0;
    if (keep && sw_last.nin <= SW_IN) {
        for (uint32_t i = 0; i < sw_last.nin; i++) sw_inside(&cd, S32(objs + ((uint32_t)sw_last.in[i] << 4) + 0xC), col, cstride, fr, nc);
    } else {
        for (uint32_t s0 = gf_sw_next(bytes, end); s0 < end; s0 = gf_sw_next(s0 + 4, end))
            for (uint32_t j = 0; j < 4; j++)
                if (U8M(s0 + j) == 0x77) sw_inside(&cd, S32(objs + ((s0 + j - bytes) << 4) + 0xC), col, cstride, fr, nc);
    }
    U8M(bytes) = 0x88;
    for (uint32_t r = 0; r < nc; r++, col += cstride) {
        float f20 = SWF(fr + 4 * r);
        uint32_t cur[3] = { ep[0], ep[1], ep[2] };
        int32_t stp[3] = { 0, 0, 0 };
        float step[3], off[3], tn[3];
        U8M(bytes) = 0x88;
        if (cd.col != col || cd.ray != r) sw_cand_set(&cd, col, r);
        const uint32_t tp = (S32(in + 0x14) + S32(in + 0x18) * r) & ~15u;
        for (uint32_t k = 0; k < 3; k++) {
            const float to = SWF(tp + 4 * k), from = SWF(in + 4 * k), sc = SWF(sw + 0x60 + 4 * k), of = SWF(sw + 0x40 + 4 * k);
            const float dir = to - from, f8 = sc * dir, tf = to + of, ff = from + of;
            const float sf = sc * ff, st = sc * tf, eps = 0x1p-23f, ad = __builtin_fabsf(f8);
            if (ad < eps * sf || ad < eps * st) { step[k] = 0.0f; off[k] = -2.0f; }
            else {
                const float inv = gf_ee_divf(1.0f, f8);
                stp[k] = 4;
                if (f8 < 0.0f) { stp[k] = -4; cur[k] -= 4; }
                step[k] = inv;
                off[k] = (sf - SWF(sw + 0xDC)) * inv;
            }
            const float g = (float)(int32_t)S16(cur[k]) * step[k];
            tn[k] = g - off[k];
        }
        {
            uint32_t e0 = cur[0], e1 = cur[1], e2 = cur[2];
            float t0 = tn[0], t1 = tn[1], t2 = tn[2];
            for (;;) {   /* the nearest key of the three lists, up to the nearest hit */
                if (t0 - t1 < 0.0f) {
                    if (t0 - t2 < 0.0f) { if (!(t0 <= f20)) break; SW_AXIS(0) }
                } else if (t1 - t2 < 0.0f) { if (!(t1 <= f20)) break; SW_AXIS(1) }
                if (!(t2 <= f20)) break;
                SW_AXIS(2)
            }
            /* the crossed objects' marks back, for the next ray or cast; an axis ends at object 0, whose byte is set
             * before each ray */
            if (keep || r + 1 < nc) {
                for (uint32_t e = cur[0]; e != e0; e += (uint32_t)stp[0]) U8M(bytes + S16(e + 2)) ^= 0x10u;
                for (uint32_t e = cur[1]; e != e1; e += (uint32_t)stp[1]) U8M(bytes + S16(e + 2)) ^= 0x20u;
                for (uint32_t e = cur[2]; e != e2; e += (uint32_t)stp[2]) U8M(bytes + S16(e + 2)) ^= 0x40u;
            }
        }
    }
    if (keep) sw_last.busy = 0;
    gf_sw_free(fr, &v0);
    gf_sw_free(mem, &v0);
    return v0;
}

/* func_00587470 (caster, broadphase, ray, filter, axis lists, results): hkpWorldRayCaster::castRay, and func_005F37A0
 * (world, ray, results): hkpWorld::castRay, the caster on the stack (bin2asm units). The debug timer entries (0x872F68,
 * never with room) are left out; the sweep's cast (broadphase vtable +0x5C) is called directly when it is 0x611EC0. */
uint32_t func_00611EC0(GF_ARGS);
static uint32_t gf_wray(uint32_t o, uint32_t bp, uint32_t ray, uint32_t flt, uint32_t axl, uint32_t res) {
#ifdef __sh__
    uint32_t ci_[8] __attribute__((aligned(16)));
#else
    static uint32_t ci_[8] __attribute__((aligned(16)));   /* host test: below 4 GiB */
#endif
    const uint32_t ci = (uint32_t)(uintptr_t)ci_;
    S32(o + 4) = ray; S32(o + 0xC) = res; S32(o + 0x10) = 0; S32(o + 8) = flt ? flt + 0x14 : 0;
    S32(o + 0x44) = S8(ray + 0x20) && flt ? flt + 0x10 : 0;
    for (uint32_t k = 0; k < 16; k += 4) S32(ci + k) = S32(ray + k);
    S32(ci + 0x10) = 1; S32(ci + 0x14) = ray + 0x10; S32(ci + 0x18) = 0x10; S32(ci + 0x1C) = axl;
    __asm__ volatile("" : : "r"(ci_), "r"(o) : "memory");   /* the two blocks are read through integers from here on */
    const uint32_t jt = S32(S32(bp) + 0x5C);
    uint32_t v;
    if (GF_IS(jt, func_00611EC0, 0x00611EC0u)) v = __wrap_func_00611EC0(bp, ci, o, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    else v = gf_rm(jt)(bp, ci, o, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    __asm__ volatile("" : : "r"(ci_), "r"(o) : "memory");
    return v;
}
uint32_t __wrap_func_00587470(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1) { return gf_wray(a0, a1, a2, a3, t0, t1); }
uint32_t __wrap_func_005F37A0(uint32_t a0, uint32_t a1, uint32_t a2) {
#ifdef __sh__
    uint32_t o[20] __attribute__((aligned(16)));
#else
    static uint32_t o[20] __attribute__((aligned(16)));
#endif
    const uint32_t oa = (uint32_t)(uintptr_t)o;
    S32(oa) = 0x0085F0A0u;
    const uint32_t v = gf_wray(oa, S32(a0 + 0x54), a1, S32(a0 + 0x70), 0, a2);
    __asm__ volatile("" : : "r"(o) : "memory");
    return v;
}

/* ---- 0x39BAD0 NNOptMotionObject pose sample (P10, build-plan/nonrender_plan_b94.md) with its channel helpers inlined:
 * rotation 0x39B210 (+ key advance 0x39B510), translation 0x39B390 (+ 0x39B730, decomp), scale 0x39B450 (+ 0x39B850).
 * The key frame still comes from 0x518EE0 (0 -> 0x51CF00 bind pose), a frame before the last one resets through
 * 0x39AC60, and key decoding stays in 0x39B6B0 / 0x39B9B0 / 0x39BA60. A key advance whose entry test fails (frame
 * before the next key, or the channel's end flag) does nothing in the original, so 0x39B730 is called only past it.
 * Float operations in the original's order and rounding (adda / madd / msub as a product then a sum, div.s
 * dc_ee_divf, sqrt.s of |x|); memory writes in the original's order. b105 DR PROF: 0x39A000-0x39BFFF 0.48 ms/f. ---- */
#include <math.h>
typedef float __attribute__((may_alias)) gf_f32a;
#define NF(a) (*(gf_f32a *)(uintptr_t)(a))
uint32_t func_00518EE0(GF_ARGS);
uint32_t func_0051CF00(GF_ARGS);
uint32_t func_0039AC60(GF_ARGS);
uint32_t func_0039B730(GF_ARGS);
uint32_t func_0039B6B0(GF_ARGS);
uint32_t func_0039B9B0(GF_ARGS);
uint32_t func_0039BA60(GF_ARGS);
static inline __attribute__((always_inline)) float gf_nn_cvt11(uint32_t k) { return (float)(int32_t)(S16(k) & 0x7FFu); }
/* 0x39B390 / 0x39B450 after the key advance: linear, or (kind 0x4000) the cubic in Horner form */
static inline __attribute__((always_inline)) float gf_nn_lin(uint32_t ch, float t) {
    const float k0 = NF(ch + 4);
    const uint32_t h = S16(ch + 2);
    const float w = NF(ch + 0x24), p0 = NF(ch + 0xC), p1 = NF(ch + 0x10);
    const float d = t - k0, u = w * d, z = 0.0f;
    if ((h & 0xC000u) == 0x4000u) {
        float c = p1 - p0;
        const float m0 = NF(ch + 0x1C), m1 = NF(ch + 0x20);
        c = c - m0; c = c - m1;
        float acc = z + m1;
        const float b = acc + m0 * u;
        acc = z + c;
        const float e = acc + u * b;
        acc = z + p0;
        return acc + u * e;
    }
    const float acc = p1 * u, om = 1.0f - u;
    return acc + p0 * om;
}
static inline __attribute__((always_inline)) float gf_nn_trans(uint32_t ch, float t) {   /* 0x39B390 */
    if (S32(ch) == 0xFFFFFFFFu) return NF(ch + 4);
    if (!(t < NF(ch + 8)) && !(S16(ch + 2) & 0x2000u)) func_0039B730(ch, 0, 0, 0, 0, 0, 0, 0, t, 0, 0, 0, 0, 0, 0, 0);
    return gf_nn_lin(ch, t);
}
static inline __attribute__((always_inline)) float gf_nn_scale(uint32_t ch, float t) {   /* 0x39B450 (+ 0x39B850) */
    if (S32(ch) == 0xFFFFFFFFu) return NF(ch + 4);
    if (!(t < NF(ch + 8)) && !(S16(ch + 2) & 0x2000u)) {
        do {
            S16(ch) = S16(ch + 2);
            NF(ch + 4) = NF(ch + 8);
            NF(ch + 0xC) = NF(ch + 0x10);
            const uint32_t k = S32(ch + 0x18);
            S32(ch + 0x14) = k;
            S16(ch + 2) = S16(k);
            NF(ch + 8) = gf_nn_cvt11(k);
            const uint32_t kind = S16(k) & 0xC000u;
            uint32_t nx;
            if (kind == 0x8000u) nx = k + 2;
            else if (kind) nx = func_0039BA60(ch + 0x10, ch + 0x1C, ch + 0x20, k, 0, 0, 0, 0, t, 0, 0, 0, 0, 0, 0, 0);
            else nx = func_0039B9B0(ch + 0x10, k, 0, 0, 0, 0, 0, 0, t, 0, 0, 0, 0, 0, 0, 0);
            S32(ch + 0x18) = nx;
        } while (NF(ch + 8) <= t);
        const float kn = NF(ch + 8), kp = NF(ch + 4);
        NF(ch + 0x24) = gf_ee_divf(1.0f, kn - kp);
    }
    return gf_nn_lin(ch, t);
}
/* returns the translation's v0 of 0x39B210: 0x39B6B0's last return in this key advance, else 0 */
static inline __attribute__((always_inline)) uint32_t gf_nn_rot(uint32_t o, uint32_t ch, float t) {   /* 0x39B210 (+ 0x39B510) */
    uint32_t v0 = 0;
    if (S32(ch) == 0xFFFFFFFFu) {
        const float q0 = NF(ch + 4), q1 = NF(ch + 8), q2 = NF(ch + 0xC), q3 = NF(ch + 0x10);
        NF(o) = q0; NF(o + 4) = q1; NF(o + 8) = q2; NF(o + 0xC) = q3;
        return 0;
    }
    if (!(t < NF(ch + 8)) && !(S16(ch + 2) & 0x800u)) {
        do {
            S16(ch) = S16(ch + 2);
            NF(ch + 4) = NF(ch + 8);
            const float a0 = NF(ch + 0x1C), a1 = NF(ch + 0x20), a2 = NF(ch + 0x24), a3 = NF(ch + 0x28);
            NF(ch + 0xC) = a0; NF(ch + 0x10) = a1; NF(ch + 0x14) = a2; NF(ch + 0x18) = a3;
            const uint32_t k = S32(ch + 0x30);
            S32(ch + 0x2C) = k;
            S16(ch + 2) = S16(k);
            NF(ch + 8) = gf_nn_cvt11(k);
            const uint32_t nx = (S16(k) & 0xC000u) == 0x8000u ? k + 2
                              : (v0 = func_0039B6B0(ch + 0x1C, k, 0, 0, 0, 0, 0, 0, t, 0, 0, 0, 0, 0, 0, 0));
            S32(ch + 0x30) = nx;
        } while (NF(ch + 8) <= t);
        const float kn = NF(ch + 8), kp = NF(ch + 4);
        NF(ch + 0x34) = gf_ee_divf(1.0f, kn - kp);
        const float b1 = NF(ch + 0x10), c1 = NF(ch + 0x20), b0 = NF(ch + 0xC), c0 = NF(ch + 0x1C);
        const float b2 = NF(ch + 0x14), c2 = NF(ch + 0x24), b3 = NF(ch + 0x18), c3 = NF(ch + 0x28);
        float acc = b1 * c1;
        acc = acc + b0 * c0;
        acc = acc + b2 * c2;
        float dot = acc + b3 * c3;
        if (dot < 0.0f) {
            dot = -dot;
            NF(ch + 0x1C) = -NF(ch + 0x1C); NF(ch + 0x20) = -NF(ch + 0x20);
            NF(ch + 0x24) = -NF(ch + 0x24); NF(ch + 0x28) = -NF(ch + 0x28);
        }
        NF(ch + 0x38) = dot;
        NF(ch + 0x3C) = gf_ee_divf(1.0f, 1.0f + dot);
    }
    const float one = 1.0f, k0 = NF(ch + 4), inv = NF(ch + 0x34), dot = NF(ch + 0x38);
    float f6 = inv * (t - k0), f7 = one - f6;
    float lim; { const uint32_t u = 0x3F7FFF58u; memcpy(&lim, &u, 4); }
    if (dot < lim) {   /* the blend weights corrected towards the arc */
        const float z = 0.0f, two = 2.0f;
        float c; { const uint32_t u = 0x403504F3u; memcpy(&c, &u, 4); }
        const float r = gf_ee_divf(one, sqrtf(fabsf(one + dot)));
        float acc = z + two;
        float g = acc - c * r;
        g = g * f6;
        acc = z + f6;
        const float h = one - g;
        const float w0 = f7 * h;
        const float ng = -g;
        const float w1 = acc + ng * f7;
        float s = two * w0;
        s = s * w1;
        acc = w1 * w1;
        acc = acc + w0 * w0;
        s = acc + dot * s;
        const float n = gf_ee_divf(one, sqrtf(fabsf(s)));
        f7 = w0 * n; f6 = w1 * n;
    }
    for (uint32_t k = 0; k < 16; k += 4) {
        const float e = NF(ch + 0x1C + k), b = NF(ch + 0xC + k);
        const float acc = e * f6;
        NF(o + k) = acc + b * f7;
    }
    return v0;
}
uint32_t __wrap_func_0039BAD0(GF_ARGS) {
#ifdef __sh__
    float kf_;   /* 0x518EE0's key-frame output: a stack slot, as the original's */
    const uint32_t kfa = (uint32_t)(uintptr_t)&kf_;
#else
    static float kf_;   /* host test: below 4 GiB */
    const uint32_t kfa = (uint32_t)(uintptr_t)&kf_;
#endif
    const uint32_t pose = a0, mo = a2, md = S32(mo + 4);
    const float t = f12, h4 = (float)(int32_t)(int16_t)S16(md + 4), h6 = (float)(int32_t)(int16_t)S16(md + 6);
    uint32_t v0 = func_00518EE0(kfa, S32(md), a2, a3, t0, t1, t2, t3, h4, h6, t, f15, f16, f17, f18, f19);
    if (!v0) return func_0051CF00(pose, a1, a2, a3, t0, t1, t2, t3, h4, h6, t, f15, f16, f17, f18, f19);
    const float fr = NF(kfa);
    if (fr < NF(mo + 8)) v0 = func_0039AC60(mo, S32(mo + 4), a2, a3, t0, t1, t2, t3, h4, h6, t, f15, f16, f17, f18, f19);
    const int32_t n = (int32_t)S32(S32(mo + 4) + 0xC);
    if (n > 0) {
        uint32_t o = pose, c = S32(mo + 0xC);
        for (int32_t i = 0; i < n; i++, o += 0x30, c += 0x40) v0 = gf_nn_rot(o + 0x10, c, fr);   /* the translation keeps 0x39B210's v0 */
        uint32_t cx = S32(mo + 0x10), cy = S32(mo + 0x14), cz = S32(mo + 0x18);
        o = pose;
        for (int32_t i = 0; i < n; i++, o += 0x30, cx += 0x28, cy += 0x28, cz += 0x28) {
            NF(o) = gf_nn_trans(cx, fr);
            NF(o + 4) = gf_nn_trans(cy, fr);
            NF(o + 8) = gf_nn_trans(cz, fr);
        }
        cx = S32(mo + 0x1C); cy = S32(mo + 0x20); cz = S32(mo + 0x24);
        o = pose;
        for (int32_t i = 0; i < n; i++, o += 0x30, cx += 0x28, cy += 0x28, cz += 0x28) {
            NF(o + 0x20) = gf_nn_scale(cx, fr);
            NF(o + 0x24) = gf_nn_scale(cy, fr);
            NF(o + 0x28) = gf_nn_scale(cz, fr);
        }
    }
    NF(mo + 8) = fr;
    return v0;
}

/* ---- 0x630FE0 hkpMoppAabbVirtualMachine query on the MOPP tree (recursive byte-code walk). The opcode table at
 * 0x827770 is constant data (.rodata): its targets are written as the switch below. Query struct (a1 / the frame copy,
 * 0x38 bytes): +0x00 / +0x10 the scaled AABB (signed, x y z), +0x20 offsets, +0x2C primitive offset, +0x30 shift,
 * +0x34 properties (slots 1-3 follow in the frame); the walk reads it through a pointer and copies it into its own frame
 * before the first change (rescale, primitive offset, properties), so a child never writes its parent's. Hits
 * ((primitive + offset) | ((chunk << 8) & this+0x34)) go to the hkArray this+0 (0x5484A0 grows it). Every compare is
 * the original's (signed), every load and store in its order; v0 is the last call's return as in the translation.
 * Unknown opcodes take the original's hkError report and re-dispatch (it loops, as the original does). b105 DR PROF:
 * 0.22 ms/f self in the translation. ---- */
uint32_t func_005B6E50(GF_ARGS);
uint32_t func_005484A0(GF_ARGS);
uint32_t func_00554BF0(GF_ARGS);
uint32_t func_00555C20(GF_ARGS);
uint32_t func_00555B10(GF_ARGS);
uint32_t __wrap_func_00630FE0(GF_ARGS);
#define GF_MQ_FIXED 0x40000000u   /* in a capacity word: rb_mopp's array, which does not grow (word +0xC: it was full) */
#define MQ_ONCE 0x008A4D40u
#define MQ_PB(k) ((uint32_t)U8M(pc + (k)))
static uint8_t gf_mq_err[832] __attribute__((aligned(16)));   /* the error report's frame (never in valid code) */
static void gf_mq_cow(uint32_t *q, uint32_t cp) {   /* the frame copy of the query, once */
    if (*q == cp) return;
    for (uint32_t k = 0; k < 0x34; k += 4) S32(cp + k) = S32(*q + k);
    S32(cp + 0x34) = S32(*q + 0x34);
    *q = cp;
}
static uint32_t gf_mq_run(uint32_t th, uint32_t q, uint32_t pc, uint32_t s1, uint32_t cp, uint32_t v0) {
    for (;;) {
        const uint32_t op = MQ_PB(0);
        int32_t lo, hi, mn, mx;
        uint32_t off;
        switch (op) {
        case 0x00: return v0;
        case 0x01: case 0x02: case 0x03: case 0x04: {   /* rescale */
            const uint32_t sh = op & 31u;
            S32(cp + 0x20) = (MQ_PB(1) + S32(q + 0x20)) << sh;
            S32(cp + 0x24) = (MQ_PB(2) + S32(q + 0x24)) << sh;
            S32(cp + 0x28) = (MQ_PB(3) + S32(q + 0x28)) << sh;
            pc += 4;
            S32(cp + 0x30) = S32(q + 0x30) + op;
            const uint32_t r = (16u - S32(cp + 0x30)) & 31u;
            S32(cp + 0x10) = (uint32_t)((int32_t)S32(th + 0x20) >> r) - S32(cp + 0x20);
            S32(cp + 0x14) = (uint32_t)((int32_t)S32(th + 0x24) >> r) - S32(cp + 0x24);
            S32(cp + 0x18) = (uint32_t)((int32_t)S32(th + 0x28) >> r) - S32(cp + 0x28);
            S32(cp + 0x00) = (1u - S32(cp + 0x20)) + (uint32_t)((int32_t)S32(th + 0x10) >> r);
            S32(cp + 0x04) = (1u - S32(cp + 0x24)) + (uint32_t)((int32_t)S32(th + 0x14) >> r);
            S32(cp + 0x08) = (1u - S32(cp + 0x28)) + (uint32_t)((int32_t)S32(th + 0x18) >> r);
            S32(cp + 0x34) = S32(q + 0x34);
            S32(cp + 0x2C) = S32(q + 0x2C);
            q = cp;
            continue;
        }
        case 0x05: pc += 2 + MQ_PB(1); continue;
        case 0x06: pc += 3 + ((MQ_PB(1) << 8) + MQ_PB(2)); continue;
        case 0x07: pc += 4 + (MQ_PB(3) + ((MQ_PB(1) << 16) + (MQ_PB(2) << 8))); continue;
        case 0x09: { const uint32_t a = MQ_PB(1); gf_mq_cow(&q, cp); pc += 2; S32(cp + 0x2C) = S32(cp + 0x2C) + a; continue; }
        case 0x0A: { const uint32_t a = (MQ_PB(1) << 8) + MQ_PB(2); gf_mq_cow(&q, cp); pc += 3; S32(cp + 0x2C) = S32(cp + 0x2C) + a; continue; }
        case 0x0B: {
            const uint32_t a = MQ_PB(4) + ((MQ_PB(3) << 8) + ((MQ_PB(1) << 24) + (MQ_PB(2) << 16)));
            gf_mq_cow(&q, cp); S32(cp + 0x2C) = a; pc += 5; continue;
        }
        case 0x0C: s1 = (MQ_PB(1) << 8) | MQ_PB(2); pc = S32(S32(th + 0x30) + 0x20) + (s1 << 9); continue;
        case 0x0D: pc += 5; continue;
        case 0x10: case 0x11: case 0x12: {   /* split on an axis */
            const uint32_t k = 4 * (op - 0x10);
            mx = (int32_t)S32(q + 0x10 + k); lo = (int32_t)MQ_PB(2); hi = (int32_t)MQ_PB(1); mn = (int32_t)S32(q + k);
            pc += 4;
            if (!(lo < mn)) { if (!(mx < hi)) return v0; continue; }
            off = MQ_PB(-1); pc += off;
            if (!(mx < hi)) continue;
            v0 = __wrap_func_00630FE0(th, q, pc - off, s1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            continue;
        }
        case 0x13: hi = (int32_t)(MQ_PB(1) << 1); lo = (int32_t)(MQ_PB(2) << 1);
            mx = (int32_t)(S32(q + 0x14) + S32(q + 0x18)); mn = (int32_t)(S32(q + 0x04) + S32(q + 0x08)); goto diag;
        case 0x14: hi = (int32_t)((MQ_PB(1) << 1) - 0xFFu); lo = (int32_t)((MQ_PB(2) << 1) - 0xFFu);
            mx = (int32_t)(S32(q + 0x14) - S32(q + 0x08)); mn = (int32_t)(S32(q + 0x04) - S32(q + 0x18)); goto diag;
        case 0x15: hi = (int32_t)(MQ_PB(1) << 1); lo = (int32_t)(MQ_PB(2) << 1);
            mx = (int32_t)(S32(q + 0x10) + S32(q + 0x18)); mn = (int32_t)(S32(q + 0x00) + S32(q + 0x08)); goto diag;
        case 0x16: hi = (int32_t)((MQ_PB(1) << 1) - 0xFFu); lo = (int32_t)((MQ_PB(2) << 1) - 0xFFu);
            mx = (int32_t)(S32(q + 0x10) - S32(q + 0x08)); mn = (int32_t)(S32(q + 0x00) - S32(q + 0x18)); goto diag;
        case 0x17: hi = (int32_t)(MQ_PB(1) << 1); lo = (int32_t)(MQ_PB(2) << 1);
            mx = (int32_t)(S32(q + 0x10) + S32(q + 0x14)); mn = (int32_t)(S32(q + 0x00) + S32(q + 0x04)); goto diag;
        case 0x18: hi = (int32_t)((MQ_PB(1) << 1) - 0xFFu); lo = (int32_t)((MQ_PB(2) << 1) - 0xFFu);
            mx = (int32_t)(S32(q + 0x10) - S32(q + 0x04)); mn = (int32_t)(S32(q + 0x00) - S32(q + 0x14)); goto diag;
        case 0x19: hi = (int32_t)(MQ_PB(1) * 3u); lo = (int32_t)(MQ_PB(2) * 3u);
            mx = (int32_t)(S32(q + 0x18) + (S32(q + 0x10) + S32(q + 0x14))); mn = (int32_t)(S32(q + 0x08) + (S32(q + 0x00) + S32(q + 0x04))); goto diag;
        case 0x1A: hi = (int32_t)(MQ_PB(1) * 3u - 0xFFu); lo = (int32_t)(MQ_PB(2) * 3u - 0xFFu);
            mx = (int32_t)((S32(q + 0x10) + S32(q + 0x14)) - S32(q + 0x08)); mn = (int32_t)((S32(q + 0x00) + S32(q + 0x04)) - S32(q + 0x18)); goto diag;
        case 0x1B: hi = (int32_t)(MQ_PB(1) * 3u - 0xFFu); lo = (int32_t)(MQ_PB(2) * 3u - 0xFFu);
            mx = (int32_t)(S32(q + 0x18) + (S32(q + 0x10) - S32(q + 0x04))); mn = (int32_t)(S32(q + 0x08) + (S32(q + 0x00) - S32(q + 0x14))); goto diag;
        case 0x1C: hi = (int32_t)(MQ_PB(1) * 3u - 0x1FEu); lo = (int32_t)(MQ_PB(2) * 3u - 0x1FEu);
            mx = (int32_t)((S32(q + 0x10) - S32(q + 0x04)) - S32(q + 0x08)); mn = (int32_t)((S32(q + 0x00) - S32(q + 0x14)) - S32(q + 0x18)); goto diag;
        diag:   /* 0x6312E0 */
            pc += 4;
            if (!(lo < mn)) { if (!(mx < hi)) return v0; continue; }
            off = MQ_PB(-1);
            if (!(mx < hi)) { pc += off; continue; }
            v0 = __wrap_func_00630FE0(th, q, pc, s1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            pc += off;
            continue;
        case 0x20: case 0x21: case 0x22: {   /* double cut, 8-bit right offset */
            const uint32_t k = 4 * (op - 0x20);
            mx = (int32_t)S32(q + 0x10 + k); hi = (int32_t)MQ_PB(1); mn = (int32_t)S32(q + k);
            pc += 3;
            if (!(hi < mn)) continue;
            off = MQ_PB(-1); pc += off;
            if (hi < mx) continue;
            v0 = __wrap_func_00630FE0(th, q, pc - off, s1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            continue;
        }
        case 0x23: case 0x24: case 0x25: {   /* split, 16-bit offsets */
            const uint32_t k = 4 * (op - 0x23);
            mx = (int32_t)S32(q + 0x10 + k); hi = (int32_t)MQ_PB(1); lo = (int32_t)MQ_PB(2); mn = (int32_t)S32(q + k);
            const uint32_t o1 = (MQ_PB(3) << 8) + MQ_PB(4);
            pc += 7;
            if (!(lo < mn)) { if (!(mx < hi)) return v0; pc += o1; continue; }
            off = (MQ_PB(-2) << 8) + MQ_PB(-1);
            pc += off;
            if (!(mx < hi)) continue;
            v0 = __wrap_func_00630FE0(th, q, (pc - off) + o1, s1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            continue;
        }
        case 0x26: case 0x27: case 0x28: {   /* single cut */
            const uint32_t k = 4 * (op - 0x26);
            mx = (int32_t)S32(q + 0x10 + k); mn = (int32_t)S32(q + k);
            if (mn < (int32_t)MQ_PB(1)) return v0;
            if (!(mx < (int32_t)MQ_PB(2))) return v0;
            pc += 3; continue;
        }
        case 0x29: case 0x2A: case 0x2B: {   /* 24-bit cut on the unscaled query */
            const uint32_t k = 4 * (op - 0x29);
            const int32_t umx = (int32_t)S32(th + 0x20 + k), umn = (int32_t)S32(th + 0x10 + k);
            const int32_t a = (int32_t)(MQ_PB(3) + ((MQ_PB(1) << 16) + (MQ_PB(2) << 8)));
            const int32_t b = (int32_t)(MQ_PB(6) + ((MQ_PB(4) << 16) + (MQ_PB(5) << 8)));
            if (umn < a) return v0;
            if (b < umx) return v0;
            pc += 7; continue;
        }
        case 0x50: off = MQ_PB(1); goto term;
        case 0x51: off = (MQ_PB(1) << 8) + MQ_PB(2); goto term;
        case 0x52: off = (MQ_PB(1) << 16) + ((MQ_PB(2) << 8) + MQ_PB(3)); goto term;
        case 0x53: off = (((MQ_PB(1) << 24) + (MQ_PB(2) << 16)) + MQ_PB(4)) + (MQ_PB(3) << 8); goto term;
        case 0x60: case 0x61: case 0x62: case 0x63:   /* properties: frame-only values (never read by this walk) */
            S32(cp + 0x34 + 4 * (op - 0x60)) = MQ_PB(1); pc += 2; goto prop;
        case 0x64: case 0x65: case 0x66: case 0x67:
            S32(cp + 0x34 + 4 * (op - 0x64)) = (MQ_PB(1) << 8) + MQ_PB(2); pc += 3; goto prop;
        case 0x68: case 0x69: case 0x6A: case 0x6B:
            S32(cp + 0x34 + 4 * (op - 0x68)) = MQ_PB(4) + ((MQ_PB(3) << 8) + ((MQ_PB(1) << 24) + (MQ_PB(2) << 16))); pc += 5;
        prop: {
            const uint32_t p0 = S32(cp + 0x34);
            gf_mq_cow(&q, cp);
            S32(cp + 0x34) = p0;
            continue;
        }
        default:
            if (op >= 0x30 && op <= 0x4F) { off = op - 0x30; goto term; }
            {   /* 0x631B08: hkError report, then the same opcode again (as the original) */
                const uint32_t e = (uint32_t)(uintptr_t)gf_mq_err;
                func_00554BF0(e + 752, e + 176, 512, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                func_00555C20(e + 752, 0x00779740u, 512, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                const uint32_t eh = S32(0x00872F5Cu);
                ((gf_fn)mips_resolve(S32(S32(eh) + 0x14)))(eh, 3, 0x1297FEDDu, e + 176, 0x007797E0u, 450, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                S32(e + 752) = 0x0084F1E0u;
                v0 = func_00555B10(e + 752, 0, 0x1297FEDDu, e + 176, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                continue;
            }
        }
    term: {   /* 0x631970: hit = (primitive + offset) | ((chunk << 8) & this+0x34), pushed on the hkArray this+0 */
            const uint32_t key = off + S32(q + 0x2C);
            const uint32_t h = key | ((s1 << 8) & S32(th + 0x34));
            const uint32_t arr = S32(th);
            if (S32(arr + 4) == (S32(arr + 8) & 0x3FFFFFFFu) && (S32(arr + 8) & GF_MQ_FIXED)) { S32(arr + 12) = 1; return v0; }
            if (S32(arr + 4) == (S32(arr + 8) & 0x3FFFFFFFu)) v0 = func_005484A0(arr, 4, key, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            const uint32_t n = S32(arr + 4);
            S32(arr + 4) = n + 1;
            S32(S32(arr) + (n << 2)) = h;
            return v0;
        }
    }
}
uint32_t __wrap_func_00630FE0(GF_ARGS) {
    uint32_t v0 = 0;
    if (!S8(MQ_ONCE)) {
        v0 = func_005B6E50(4, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
        U8M(MQ_ONCE) = (uint8_t)v0;
        if (!S8(MQ_ONCE)) return v0;
    }
#ifdef __sh__
    uint32_t f[17] __attribute__((aligned(8)));   /* the query copy (+ property slots 1-3), on the stack as the original's */
    return gf_mq_run(a0, a1, a2, a3, (uint32_t)(uintptr_t)f, v0);
#else
    static uint32_t pool[1024][17];   /* host test: frames below 4 GiB */
    static unsigned depth;
    const uint32_t r = gf_mq_run(a0, a1, a2, a3, (uint32_t)(uintptr_t)pool[depth++ & 1023], v0);
    depth--;
    return r;
#endif
}

/* ---- 0x62F5E0 hkpMoppLongRayVirtualMachine query on the MOPP tree (recursive byte-code walk with ray clipping).
 * Opcode table 0x8275C0 (constant data) written as the switch. Args: this, the rescaled query (a1: +0x00 offsets,
 * +0x10 shift, +0x14 scale, +0x18 primitive offset, +0x1C properties), pc, the ray (a3: from[4], to[4], clipped in
 * place) and the chunk id (t0). A split the ray straddles recurses on the near child with a clipped frame copy of the
 * ray, clips the ray to the far child, and after a hit (this+0x54 early-out fraction < 1) re-derives the ray end from
 * this+0x20 / +0x30 in the rescaled space. Leaves fetch the child shape (container vtable +0x1C into a frame buffer),
 * ask the filter (+0x8, hkBool out), then cast (shape +0x28 with the output this+0x58, or +0x18 with the collector).
 * Float operations in the original's order and rounding (madd as product then sum, div.s dc_ee_divf); every load and
 * store in its order (the 16-byte ray copies of the slab cuts from 16-byte-aligned addresses, as lq); v0 is the last
 * call's return as in the translation. b105 DR PROF: 0.41 ms/f self in the translation. ---- */
uint32_t __wrap_func_0062F5E0(GF_ARGS);
#define MR_ONCE 0x008A4D38u
static uint8_t gf_mr_err[544] __attribute__((aligned(16)));   /* the error report's frame (never in valid code) */
static inline __attribute__((always_inline)) float gf_mr_u8f(uint32_t b) { return (float)(int32_t)b; }
static void gf_mr_cow(uint32_t *q, uint32_t lq) {   /* the frame copy of the query, once */
    if (*q == lq) return;
    for (uint32_t k = 0; k < 0x20; k += 4) S32(lq + k) = S32(*q + k);
    *q = lq;
}
static inline __attribute__((always_inline)) void gf_mr_lerp(uint32_t dst, uint32_t a, uint32_t b, float t) {
    const float u = 1.0f - t;
    for (uint32_t k = 0; k < 16; k += 4) {
        const float x = NF(a + k), y = NF(b + k);
        const float acc = u * x;
        NF(dst + k) = acc + t * y;
    }
}
static inline __attribute__((always_inline)) void gf_mr_reend(uint32_t th, uint32_t q, uint32_t s1, float f2) {   /* ray end at the early-out fraction */
    const float f3 = 1.0f - f2;
    float e[4];
    for (uint32_t k = 0; k < 16; k += 4) {
        const float a = NF(th + 0x20 + k), b = NF(th + 0x30 + k);
        const float acc = f3 * a;
        e[k >> 2] = acc + f2 * b;
    }
    const uint32_t ci = S32(th + 0x10);
    for (uint32_t k = 0; k < 16; k += 4) NF(s1 + 16 + k) = e[k >> 2] - NF(ci + 16 + k);
    const float sc = NF(q + 0x14);
    for (uint32_t k = 0; k < 16; k += 4) NF(s1 + 16 + k) = NF(s1 + 16 + k) * sc;
    for (uint32_t k = 0; k < 16; k += 4) NF(s1 + 16 + k) = NF(s1 + 16 + k) - NF(q + k);
}
#ifdef __sh__
#define MR_TFRAME(n) uint8_t n##_[0x220] __attribute__((aligned(16))); const uint32_t n = (uint32_t)(uintptr_t)n##_
#else
static uint8_t gf_mr_tpool[64][0x220] __attribute__((aligned(16)));
static unsigned gf_mr_tdepth;
#define MR_TFRAME(n) const uint32_t n = (uint32_t)(uintptr_t)gf_mr_tpool[gf_mr_tdepth++ & 63]
#endif
/* leaf (0x6306D0): t = 0x20-byte call structs at +0x200, the shape buffer at +0 */
static __attribute__((noinline)) uint32_t gf_mr_leaf(uint32_t th, uint32_t q, uint32_t chunk, uint32_t key) {
    MR_TFRAME(tf);
    uint32_t v0;
    const uint32_t ctr = S32(th + 0x64);
    key = key + S32(q + 0x18);
    const uint32_t s1 = key | ((chunk << 8) & S32(th + 0x68));
    const uint32_t sh = v0 = gf_rm(S32(S32(ctr) + 0x1C))(ctr, s1, tf, key, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    const uint32_t flt = S32(th + 0x44);
    if (flt) {
        v0 = gf_rm(S32(S32(flt) + 8))(tf + 0x218, flt, th + 0x20, sh, S32(th + 0x64), s1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        if (!S8(tf + 0x218)) goto out;
    }
    const uint32_t o = S32(th + 0x58);
    if (o) {
        S32(o + 0x40) = S32(o + 0x40) + 1;
        v0 = gf_rm(S32(S32(sh) + 0x28))(tf + 0x21C, sh, th + 0x20, S32(th + 0x58), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        const uint32_t o2 = S32(th + 0x58);
        S32(o2 + 0x40) = S32(o2 + 0x40) - 1;
        if (!S8(tf + 0x21C)) goto out;
        U8M(th + 0x50) = (uint8_t)S8(tf + 0x21C);
        S32(th + 0x54) = S32(S32(th + 0x58) + 0x10);
        const uint32_t o3 = S32(th + 0x58);
        S32(o3 + (S32(o3 + 0x40) << 2) + 0x20) = s1;
        goto out;
    }
    {
        const uint32_t col = S32(th + 0x60);
        S32(tf + 0x20C) = col;
        S32(tf + 0x208) = S32(col + 8);
        S32(tf + 0x204) = s1;
        S32(tf + 0x200) = sh;
        v0 = gf_rm(S32(S32(sh) + 0x18))(sh, th + 0x20, tf + 0x200, S32(th + 0x5C), 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        S32(th + 0x54) = S32(S32(th + 0x5C) + 4);
    }
out:
#ifndef __sh__
    gf_mr_tdepth--;
#endif
    return v0;
}
static uint32_t gf_mr_run(uint32_t th, uint32_t q, uint32_t pc, uint32_t s1, uint32_t chunk, uint32_t lr, uint32_t lq, uint32_t v0) {
    for (;;) {
        const uint32_t op = MQ_PB(0);
        uint32_t s0 = 999, s6, s7 = 0, ax, key;
        float f24, f25, f0, f6, clo, chi;
        switch (op) {
        case 0x00: return v0;
        case 0x01: case 0x02: case 0x03: case 0x04: {   /* rescale: the ray in place, the query into the frame copy */
            const float f1 = gf_mr_u8f(MQ_PB(3)), f2 = gf_mr_u8f(MQ_PB(2)), f3 = gf_mr_u8f(MQ_PB(1)), z = 0.0f;
            const float f4 = (float)(int32_t)(1u << (op & 31));
            pc += 4;
            /* each word: the difference (stored by the original, then reloaded) times f4; one pass, no loop (ws-cg) */
            NF(s1 + 0x00) = (NF(s1 + 0x00) - f3) * f4; NF(s1 + 0x04) = (NF(s1 + 0x04) - f2) * f4;
            NF(s1 + 0x08) = (NF(s1 + 0x08) - f1) * f4; NF(s1 + 0x0C) = (NF(s1 + 0x0C) - z) * f4;
            NF(s1 + 0x10) = (NF(s1 + 0x10) - f3) * f4; NF(s1 + 0x14) = (NF(s1 + 0x14) - f2) * f4;
            NF(s1 + 0x18) = (NF(s1 + 0x18) - f1) * f4; NF(s1 + 0x1C) = (NF(s1 + 0x1C) - z) * f4;
            NF(lq + 0x00) = (NF(q + 0x00) + f3) * f4; NF(lq + 0x04) = (NF(q + 0x04) + f2) * f4;
            NF(lq + 0x08) = (NF(q + 0x08) + f1) * f4; NF(lq + 0x0C) = (NF(q + 0x0C) + z) * f4;
            S32(lq + 0x10) = S32(q + 0x10) + op;
            NF(lq + 0x14) = NF(q + 0x14) * f4;
            S32(lq + 0x1C) = S32(q + 0x1C);
            S32(lq + 0x18) = S32(q + 0x18);
            q = lq;
            continue;
        }
        case 0x05: pc += 2 + MQ_PB(1); continue;
        case 0x06: pc += 3 + ((MQ_PB(1) << 8) + MQ_PB(2)); continue;
        case 0x07: pc += 4 + (MQ_PB(3) + ((MQ_PB(1) << 16) + (MQ_PB(2) << 8))); continue;
        case 0x09: { const uint32_t a = MQ_PB(1); gf_mr_cow(&q, lq); pc += 2; S32(lq + 0x18) = S32(lq + 0x18) + a; continue; }
        case 0x0A: { const uint32_t a = (MQ_PB(1) << 8) + MQ_PB(2); gf_mr_cow(&q, lq); pc += 3; S32(lq + 0x18) = S32(lq + 0x18) + a; continue; }
        case 0x0B: {
            const uint32_t a = MQ_PB(4) + ((MQ_PB(3) << 8) + ((MQ_PB(1) << 24) + (MQ_PB(2) << 16)));
            gf_mr_cow(&q, lq); S32(lq + 0x18) = a; pc += 5; continue;
        }
        case 0x0C: chunk = (MQ_PB(1) << 8) | MQ_PB(2); pc = S32(S32(th + 0x10) + 0x20) + (chunk << 9); continue;
        case 0x0D: pc += 5; continue;
        case 0x10: case 0x11: case 0x12:
            s0 = op - 0x10; f25 = gf_mr_u8f(MQ_PB(1)); f24 = gf_mr_u8f(MQ_PB(2));
            f0 = NF(s1 + 4 * s0); f6 = NF(s1 + 4 * s0 + 16); goto sp4;
        case 0x13: f0 = NF(s1 + 4) + NF(s1 + 8); f6 = NF(s1 + 20) + NF(s1 + 24);
            f25 = (float)(int32_t)(MQ_PB(1) << 1); f24 = (float)(int32_t)(MQ_PB(2) << 1); goto sp4;
        case 0x14: f6 = NF(s1 + 20) - NF(s1 + 24); f0 = NF(s1 + 4) - NF(s1 + 8);
            f25 = (float)(int32_t)((MQ_PB(1) << 1) - 255u); f24 = (float)(int32_t)((MQ_PB(2) << 1) - 255u); goto sp4;
        case 0x15: f0 = NF(s1 + 0) + NF(s1 + 8); f6 = NF(s1 + 16) + NF(s1 + 24);
            f25 = (float)(int32_t)(MQ_PB(1) << 1); f24 = (float)(int32_t)(MQ_PB(2) << 1); goto sp4;
        case 0x16: f6 = NF(s1 + 16) - NF(s1 + 24); f0 = NF(s1 + 0) - NF(s1 + 8);
            f25 = (float)(int32_t)((MQ_PB(1) << 1) - 255u); f24 = (float)(int32_t)((MQ_PB(2) << 1) - 255u); goto sp4;
        case 0x17: f0 = NF(s1 + 0) + NF(s1 + 4); f6 = NF(s1 + 16) + NF(s1 + 20);
            f25 = (float)(int32_t)(MQ_PB(1) << 1); f24 = (float)(int32_t)(MQ_PB(2) << 1); goto sp4;
        case 0x18: f6 = NF(s1 + 16) - NF(s1 + 20); f0 = NF(s1 + 0) - NF(s1 + 4);
            f25 = (float)(int32_t)((MQ_PB(1) << 1) - 255u); f24 = (float)(int32_t)((MQ_PB(2) << 1) - 255u); goto sp4;
        case 0x19: { const float a = NF(s1 + 0) + NF(s1 + 4); f0 = NF(s1 + 8) + a; const float b = NF(s1 + 16) + NF(s1 + 20); f6 = NF(s1 + 24) + b;
            f25 = (float)(int32_t)(MQ_PB(1) * 3u); f24 = (float)(int32_t)(MQ_PB(2) * 3u); goto sp4; }
        case 0x1A: { const float a = NF(s1 + 0) + NF(s1 + 4); f0 = a - NF(s1 + 8); const float b = NF(s1 + 16) + NF(s1 + 20); f6 = b - NF(s1 + 24);
            f25 = (float)(int32_t)(MQ_PB(1) * 3u - 255u); f24 = (float)(int32_t)(MQ_PB(2) * 3u - 255u); goto sp4; }
        case 0x1B: { const float a = NF(s1 + 0) - NF(s1 + 4); f0 = NF(s1 + 8) + a; const float b = NF(s1 + 16) - NF(s1 + 20); f6 = NF(s1 + 24) + b;
            f25 = (float)(int32_t)(MQ_PB(1) * 3u - 255u); f24 = (float)(int32_t)(MQ_PB(2) * 3u - 255u); goto sp4; }
        case 0x1C: { const float a = NF(s1 + 0) - NF(s1 + 4); f0 = a - NF(s1 + 8); const float b = NF(s1 + 16) - NF(s1 + 20); f6 = b - NF(s1 + 24);
            f25 = (float)(int32_t)(MQ_PB(1) * 3u - 510u); f24 = (float)(int32_t)(MQ_PB(2) * 3u - 510u); goto sp4; }
        sp4:   /* 0x62FB28 */
            pc += 4; s6 = MQ_PB(-1); s7 = 0; goto split;
        case 0x20: case 0x21: case 0x22:   /* double cut: planes pc1, pc1 + 1 */
            s0 = op - 0x20; f24 = gf_mr_u8f(MQ_PB(1));
            pc += 3; s6 = MQ_PB(-1); f0 = NF(s1 + 4 * s0); s7 = 0; f6 = NF(s1 + 4 * s0 + 16); f25 = 1.0f + f24;
            goto split;
        case 0x23: case 0x24: case 0x25:   /* 16-bit offsets */
            s0 = op - 0x23; f25 = gf_mr_u8f(MQ_PB(1)); f24 = gf_mr_u8f(MQ_PB(2));
            f0 = NF(s1 + 4 * s0); f6 = NF(s1 + 4 * s0 + 16);
            s7 = (MQ_PB(3) << 8) + MQ_PB(4); pc += 7; s6 = (MQ_PB(-2) << 8) + MQ_PB(-1);
            goto split;
        case 0x26: case 0x27: case 0x28:   /* slab cut */
            ax = op - 0x26; clo = gf_mr_u8f(MQ_PB(1)); chi = gf_mr_u8f(MQ_PB(2)); pc += 3; goto cut;
        case 0x29: case 0x2A: case 0x2B: {   /* 24-bit slab cut on the unscaled range */
            ax = op - 0x29;
            const float off = NF(q + 4 * ax), s24 = NF(th + 0x14), sc = NF(q + 0x14);
            const float a = (float)(int32_t)(MQ_PB(3) + ((MQ_PB(1) << 16) + (MQ_PB(2) << 8)));
            const float b = (float)(int32_t)(MQ_PB(6) + ((MQ_PB(4) << 16) + (MQ_PB(5) << 8)));
            pc += 7;
            clo = s24 * a; chi = s24 * b; clo = clo * sc; chi = chi * sc; clo = clo - off; chi = chi - off;
            goto cut;
        }
        case 0x50: key = MQ_PB(1); goto leaf;
        case 0x51: key = MQ_PB(2) + (MQ_PB(1) << 8); goto leaf;
        case 0x52: key = (MQ_PB(1) << 16) + ((MQ_PB(2) << 8) + MQ_PB(3)); goto leaf;
        case 0x53: key = (((MQ_PB(1) << 24) + (MQ_PB(2) << 16)) + MQ_PB(4)) + (MQ_PB(3) << 8); goto leaf;
        case 0x60: case 0x61: case 0x62: case 0x63: S32(lq + 0x1C + 4 * (op - 0x60)) = MQ_PB(1); pc += 2; goto prop;
        case 0x64: case 0x65: case 0x66: case 0x67: S32(lq + 0x1C + 4 * (op - 0x64)) = (MQ_PB(1) << 8) + MQ_PB(2); pc += 3; goto prop;
        case 0x68: case 0x69: case 0x6A: case 0x6B:
            S32(lq + 0x1C + 4 * (op - 0x68)) = MQ_PB(4) + ((MQ_PB(3) << 8) + ((MQ_PB(1) << 24) + (MQ_PB(2) << 16))); pc += 5;
        prop: {
            const uint32_t p0 = S32(lq + 0x1C);
            gf_mr_cow(&q, lq);
            S32(lq + 0x1C) = p0;
            continue;
        }
        default:
            if (op >= 0x30 && op <= 0x4F) { key = op - 0x30; goto leaf; }
            {   /* 0x630AB0: hkError report (message buffer, then the stream object), then the same opcode again (as the original) */
                const uint32_t b = (uint32_t)(uintptr_t)gf_mr_err, st = b + 512;
                func_00554BF0(st, b, 512, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                func_00555C20(st, 0x00779670u, 512, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                const uint32_t eh = S32(0x00872F5Cu);
                ((gf_fn)mips_resolve(S32(S32(eh) + 0x14)))(eh, 3, 0x1298FEDDu, b, 0x00779710u, 546, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                S32(st) = 0x0084F1E0u;
                v0 = func_00555B10(st, 0, 0x1298FEDDu, b, 0x00779710u, 546, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                continue;
            }
        }
    leaf:
        return gf_mr_leaf(th, q, chunk, key);
    split:   /* 0x62FB38 */
        if (f6 < f24 && f0 < f24) { pc += s7; continue; }
        pc += s6;
        if (!(f0 <= f25) && !(f6 <= f25)) continue;
        {   /* 0x62FB70: the ray straddles */
            const float f23 = f0 - f25, f22 = f0 - f24, f21 = f6 - f25, f20 = f6 - f24;
            for (uint32_t k = 0; k < 0x20; k += 4) S32(lr + k) = S32(s1 + k);
            if (f23 < f21) {
                if (f23 * f21 < 0.0f) gf_mr_lerp(lr + 16, s1, s1 + 16, gf_ee_divf(f23, f23 - f21));
                v0 = __wrap_func_0062F5E0(th, q, (pc - s6) + s7, lr, chunk, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                if (f22 * f20 < 0.0f) gf_mr_lerp(s1, s1, s1 + 16, gf_ee_divf(f22, f22 - f20));
                const float hf = NF(th + 0x54);
                if (!(hf < 1.0f)) continue;
                gf_mr_reend(th, q, s1, hf);
                if (!((int32_t)s0 < 3)) continue;
                if (!(NF(s1 + 16 + 4 * s0) < f24)) continue;
                return v0;
            }
            if (f22 * f20 < 0.0f) gf_mr_lerp(lr + 16, s1, s1 + 16, gf_ee_divf(f22, f22 - f20));
            v0 = __wrap_func_0062F5E0(th, q, pc, lr, chunk, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            if (f23 * f21 < 0.0f) gf_mr_lerp(s1, s1, s1 + 16, gf_ee_divf(f23, f23 - f21));
            const float hf = NF(th + 0x54);
            if (hf < 1.0f) {
                gf_mr_reend(th, q, s1, hf);
                if ((int32_t)s0 < 3 && !(NF(s1 + 16 + 4 * s0) <= f25)) return v0;
            }
            pc = (pc - s6) + s7;
            continue;
        }
    cut: {   /* 0x6301F0: clip the ray to [clo, chi] on axis ax */
            const float f5 = NF(s1 + 4 * ax), f4 = NF(s1 + 16 + 4 * ax);
            uint32_t e;
            if (f5 < f4) { if (f4 < clo) return v0; if (!(f5 <= chi)) return v0; e = 0; }
            else { if (f5 < clo) return v0; if (!(f4 <= chi)) return v0; e = 1; }
            uint32_t tfr[4], tto[4];
            float tf[4], tt[4];
            for (uint32_t k = 0; k < 4; k++) tfr[k] = S32((s1 & ~15u) + 4 * k);
            for (uint32_t k = 0; k < 4; k++) tto[k] = S32(((s1 + 16) & ~15u) + 4 * k);
            memcpy(tf, tfr, 16); memcpy(tt, tto, 16);
            const float f7 = f5 - chi, f2 = f4 - chi;
            if (f7 * f2 < 0.0f) {
                const float t = gf_ee_divf(f7, f7 - f2), u = 1.0f - t;
                const uint32_t d = s1 + ((1u - e) << 4);
                for (uint32_t k = 0; k < 4; k++) { const float acc = u * tf[k]; NF(d + 4 * k) = acc + t * tt[k]; }
            }
            const float g5 = f5 - clo, g2 = f4 - clo;
            if (!(g5 * g2 < 0.0f)) continue;
            const float t = gf_ee_divf(g5, g5 - g2), u = 1.0f - t;
            const uint32_t d = s1 + (e << 4);
            for (uint32_t k = 0; k < 4; k++) { const float acc = u * tf[k]; NF(d + 4 * k) = acc + t * tt[k]; }
            continue;
        }
    }
}
uint32_t __wrap_func_0062F5E0(GF_ARGS) {
    uint32_t v0 = 0;
    if (!S8(MR_ONCE)) {
        v0 = func_005B6E50(4, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
        U8M(MR_ONCE) = (uint8_t)v0;
        if (!S8(MR_ONCE)) return v0;
    }
#ifdef __sh__
    uint32_t f[20] __attribute__((aligned(16)));   /* ray copy (8) + query copy (8 + property slots 1-3) */
    return gf_mr_run(a0, a1, a2, a3, t0, (uint32_t)(uintptr_t)f, (uint32_t)(uintptr_t)(f + 8), v0);
#else
    static uint32_t pool[512][20] __attribute__((aligned(16)));   /* host test: frames below 4 GiB */
    static unsigned depth;
    uint32_t *f = pool[depth++ & 511];
    const uint32_t r = gf_mr_run(a0, a1, a2, a3, t0, (uint32_t)(uintptr_t)f, (uint32_t)(uintptr_t)(f + 8), v0);
    depth--;
    return r;
#endif
}

/* ---- 0x5F3840 (called from the TtSimulate step 0x5DD240): the largest per-element buffer size over this+0x28[0..n)
 * (n = this+0x2C), walked from the last element down: e+0xC + ((e+0x50 << 7) + 0x90) + ((e+0x14 << 2) + 8) + 0x10,
 * a signed maximum starting at 0 (slt / movz: a later equal value wins, same value). 32-bit wrapping adds as addu.
 * g55 DR PROF: 46 samples self (5CABB0 60, 611EC0 32). ---- */
uint32_t __wrap_func_005F3840(GF_ARGS) {
    int32_t i = (int32_t)(S32(a0 + 0x2C) - 1u);
    uint32_t v0 = 0;
    if (i < 0) return v0;
    const uint32_t arr = S32(a0 + 0x28);
    for (; i >= 0; i--) {
        const uint32_t e = S32(arr + 4u * (uint32_t)i);
        const uint32_t v = S32(e + 0xC) + (((S32(e + 0x50) << 7) + 0x90u) + ((S32(e + 0x14) << 2) + 8u)) + 0x10u;
        if (!((int32_t)v < (int32_t)v0)) v0 = v;
    }
    return v0;
}

/* ---- 0x5CABB0 batch entity AABB update (MW -O0 Havok code; called from the broadphase gather 0x636AB0 and the
 * integrate step 0x5DE980). a0 = the collision input (+0x04 tolerance, halved; +0x20 / +0x30 quantisation offsets for
 * min / max, +0x40 scale), a1 = entity array, a2 = count. Per entity E (collidable at E+0x10, motion at E+0xE0):
 * - no child AABBs (u16 E+0x50 == 0): shape getAabb (vtable +0x24) into a frame AABB, widened by E+0x180 * E+0x17C,
 *   bounded by the sphere E+0x130 +- (E+0x180 + tol) and the shape AABB, swept to the motion position (+0x40);
 * - child AABBs: 0x5A9530 fills a frame block (transforms at +0x120 / +0x160, +0x110 sub-step records), then per
 *   container key (+0x10 first, +0x14 next, +0x20 enabled, +0x1C child shape into a frame buffer) the child's AABB
 *   centre is transformed and swept, the child entry (32 bytes at E+0x54[i]) quantised, and the entity AABB merged;
 *   the entries then get their min.x sort rank in byte +0x1F (0x5CD2A0 on (min.x, index) pairs from the 0x872F58
 *   stack allocator; 256 or more children: ranks 0-255 in order).
 * The collidable's AABB (E+0x30) is (v + offset) * scale clamped to [0x8198A0, 0x76D750] then cvt.w.s, the swept
 * bounds as byte offsets with a common shift. Every float operation in the original's order and rounding (adda / madd:
 * product then sum), min / max as their c.lt / c.le selects. v0 and the translation's a2 (hi word given to
 * mips_resolve_w at the +0x20 / free sites) are reproduced. g55 DR PROF: 60 samples self, the hottest Havok
 * function still translated. ---- */
uint32_t func_005A9530(GF_ARGS);
uint32_t func_005CD2A0(GF_ARGS);
#define CB_HI 0x0076D750u   /* quantised AABB upper limits (x y z w) */
#define CB_LO 0x008198A0u   /* lower limits */
#define CB_ALLOC 0x00872F58u   /* stack allocator object pointer */
static inline __attribute__((always_inline)) uint32_t gf_cb_sgn(uint32_t v) { return (uint32_t)((int32_t)v >> 31); }
static inline __attribute__((always_inline)) float gf_cb_min(float m, float p) { return (m < p) ? m : p; }    /* c.lt m, p */
static inline __attribute__((always_inline)) float gf_cb_max(float m, float p) { return (m <= p) ? p : m; }   /* c.le m, p */
static inline __attribute__((always_inline)) int32_t gf_cb_q(float v, float off, float sc, float hi, float lo) {
    float q = v + off;
    q = q * sc;
    if (!(q < hi)) q = hi;
    if (q <= lo) q = lo;
    return (int32_t)q;
}
static __attribute__((noinline)) void gf_cb_q4(uint32_t d, const float *v, uint32_t s5, uint32_t off) {
    for (uint32_t k = 0; k < 4; k++)
        S32(d + 4 * k) = (uint32_t)gf_cb_q(v[k], NF(s5 + off + 4 * k), NF(s5 + 0x40 + 4 * k), NF(CB_HI + 4 * k), NF(CB_LO + 4 * k));
}
/* swept bounds as offsets from the stored ints: shifted until their OR fits a byte (by 4 while >= 0x800, then by 1 while
 * >= 0x100; signed compares, so a negative offset means no shift). Returns d2 (z min offset) and d4 (y max offset). */
static __attribute__((noinline)) void gf_cb_exp(uint32_t d, const float *lo, const float *hi, uint32_t s5,
                                                            int32_t *od2, int32_t *od4) {
    int32_t l[3], h[3];
    for (uint32_t k = 0; k < 3; k++)
        l[k] = gf_cb_q(lo[k], NF(s5 + 0x20 + 4 * k), NF(s5 + 0x40 + 4 * k), NF(CB_HI + 4 * k), NF(CB_LO + 4 * k));
    for (uint32_t k = 0; k < 3; k++)
        h[k] = gf_cb_q(hi[k], NF(s5 + 0x30 + 4 * k), NF(s5 + 0x40 + 4 * k), NF(CB_HI + 4 * k), NF(CB_LO + 4 * k));
    const uint32_t d0 = S32(d) - (uint32_t)l[0], d1 = S32(d + 4) - (uint32_t)l[1], d2 = S32(d + 8) - (uint32_t)l[2];
    const uint32_t d3 = (uint32_t)h[0] - S32(d + 0x10), d4 = (uint32_t)h[1] - S32(d + 0x14), d5 = (uint32_t)h[2] - S32(d + 0x18);
    uint32_t t = d0 | d1 | d2 | d3 | d4 | d5, s = 0;
    while (!((int32_t)t < 0x800)) { t >>= 4; s += 4; }
    while (!((int32_t)t < 0x100)) { t >>= 1; s += 1; }
    U8M(d + 0xF) = (uint8_t)s;
    U8M(d + 0xC) = (uint8_t)((int32_t)d0 >> s);
    U8M(d + 0xD) = (uint8_t)((int32_t)d1 >> s);
    U8M(d + 0xE) = (uint8_t)((int32_t)d2 >> s);
    U8M(d + 0x1C) = (uint8_t)((int32_t)d3 >> s);
    U8M(d + 0x1D) = (uint8_t)((int32_t)d4 >> s);
    U8M(d + 0x1E) = (uint8_t)((int32_t)d5 >> s);
    *od2 = (int32_t)d2 >> s;
    *od4 = (int32_t)d4 >> s;
}
/* p = T+0x30 + ((x * T+0 + y * T+0x10) + z * T+0x20) per row, w = 0 */
static inline __attribute__((always_inline)) void gf_cb_xf(float *o, uint32_t T, float x, float y, float z) {
    for (uint32_t j = 0; j < 3; j++) {
        const float acc = x * NF(T + 4 * j) + y * NF(T + 0x10 + 4 * j);
        const float s = acc + z * NF(T + 0x20 + 4 * j);
        o[j] = NF(T + 0x30 + 4 * j) + s;
    }
    o[3] = 0.0f;
}
static inline __attribute__((always_inline)) void gf_cb_merge(float *mn, float *mx, const float *p) {
    for (uint32_t k = 0; k < 4; k++) mn[k] = gf_cb_min(mn[k], p[k]);
    for (uint32_t k = 0; k < 4; k++) mx[k] = gf_cb_max(mx[k], p[k]);
}
/* frame: AABB out +0x000 (0x20), child shape buffer +0x030 (0x200), 0x5A9530 block +0x230 (0x1A0) */
#define CB_FRAME 0x3D0
#ifndef __sh__
static uint8_t gf_cb_pool[4][CB_FRAME] __attribute__((aligned(16)));
static unsigned gf_cb_depth;
#endif
uint32_t __wrap_func_005CABB0(GF_ARGS) {
#ifdef __sh__
    uint8_t fr_[CB_FRAME] __attribute__((aligned(16)));
    const uint32_t fr = (uint32_t)(uintptr_t)fr_;
#else
    const uint32_t fr = (uint32_t)(uintptr_t)gf_cb_pool[gf_cb_depth++ & 3];
#endif
    const uint32_t ab = fr, buf = fr + 0x30, ms = fr + 0x230, hfr = gf_cb_sgn(fr);
    const uint32_t s5 = a0;
    const float tol = 0.5f * NF(a0 + 4);
    uint32_t v0 = 0, ra2 = a2;   /* the translation's v0 / a2 */
    for (int32_t i = 0; i < (int32_t)a2; i++) {
        const uint32_t E = S32(a1 + 4u * (uint32_t)i), C = E + 0x10, shape = S32(E + 0x10);
        const uint32_t n = S16(E + 0x50);
        if (n == 0) {   /* 0x5CC8F8 */
            v0 = gf_rm(S32(S32(shape) + 0x24))(shape, E + 0xE0, ab, a3, t0, t1, t2, t3, tol, f13, f14, f15, f16, f17, f18, f19);
            const float mn[4] = { NF(ab), NF(ab + 4), NF(ab + 8), NF(ab + 0xC) };
            const float mx[4] = { NF(ab + 0x10), NF(ab + 0x14), NF(ab + 0x18), NF(ab + 0x1C) };
            const float r = NF(E + 0x180), R = r + tol, d = r * NF(E + 0x17C);
            float lo[3], hi[3];
            for (uint32_t k = 0; k < 3; k++) { lo[k] = mn[k] - d; hi[k] = mx[k] + d; }
            const float cx = NF(E + 0x130), cy = NF(E + 0x134), cz = NF(E + 0x138);
            const float cmn[3] = { cx - R, cy - R, cz - R }, cmx[3] = { cx + R, cy + R, cz + R };
            for (uint32_t k = 0; k < 3; k++) lo[k] = gf_cb_max(lo[k], cmn[k]);
            for (uint32_t k = 0; k < 3; k++) lo[k] = gf_cb_min(lo[k], mn[k]);
            for (uint32_t k = 0; k < 3; k++) hi[k] = gf_cb_min(hi[k], cmx[k]);
            for (uint32_t k = 0; k < 3; k++) hi[k] = gf_cb_max(hi[k], mx[k]);
            const uint32_t M = E + 0xE0;
            const float mv[3] = { NF(M + 0x40) - cx, NF(M + 0x44) - cy, NF(M + 0x48) - cz };
            float slo[3], shi[3];
            for (uint32_t k = 0; k < 3; k++) {
                const float ng = (0.0f < mv[k]) ? 0.0f : mv[k], ps = (0.0f <= mv[k]) ? mv[k] : 0.0f;
                slo[k] = lo[k] + ng;
                shi[k] = hi[k] + ps;
            }
            gf_cb_q4(C + 0x20, mn, s5, 0x20);
            gf_cb_q4(C + 0x30, mx, s5, 0x30);
            int32_t d2, d4;
            gf_cb_exp(C + 0x20, slo, shi, s5, &d2, &d4);
            ra2 = (uint32_t)d4;
            continue;
        }
        const uint32_t ch0 = S32(C + 0x44);
        const uint32_t cont = v0 = gf_rm(S32(S32(shape) + 0x1C))(shape, a1, ra2, a3, t0, t1, t2, t3, tol, f13, f14, f15, f16, f17, f18, f19);
        v0 = func_005A9530(E + 0xE0, ms, ra2, a3, t0, t1, t2, t3, tol, f13, f14, f15, f16, f17, f18, f19);
        float emn[4], emx[4], smn[4], smx[4];
        for (uint32_t k = 0; k < 4; k++) emn[k] = NF(E + 0x130 + 4 * k);
        for (uint32_t k = 0; k < 4; k++) emx[k] = NF(E + 0x130 + 4 * k);
        for (uint32_t k = 0; k < 4; k++) { smn[k] = emn[k]; smx[k] = emx[k]; }
        uint32_t key = v0 = ((gf_fn)mips_resolve_w(S32(S32(cont) + 0x10), hfr, 0u, 0u))(cont, fr, ra2, a3, t0, t1, t2, t3, tol, f13, f14, f15, f16, f17, f18, f19);
        uint32_t s4 = ch0;
        while (key != 0xFFFFFFFFu) {
            v0 = ((gf_fn)mips_resolve_w(S32(S32(cont) + 0x20), 0u, gf_cb_sgn(ra2), 0u))(cont, key, ra2, a3, t0, t1, t2, t3, tol, f13, f14, f15, f16, f17, f18, f19);
            if (!v0) {   /* disabled child */
                S32(s4) = 0x7FFFFFFFu; S32(s4 + 4) = 0x7FFFFFFFu; S32(s4 + 8) = 0x7FFFFFFFu; S32(s4 + 0xC) = 0;
                S32(s4 + 0x10) = 0; S32(s4 + 0x14) = 0; S32(s4 + 0x18) = 0; S32(s4 + 0x1C) = 0;
            } else {
                const uint32_t chd = v0 = gf_rm(S32(S32(cont) + 0x1C))(cont, key, buf, a3, t0, t1, t2, t3, tol, f13, f14, f15, f16, f17, f18, f19);
                v0 = gf_rm(S32(S32(chd) + 0x24))(chd, E + 0xE0, ab, a3, t0, t1, t2, t3, tol, f13, f14, f15, f16, f17, f18, f19);
                const uint32_t cb = ab;
                const float mn[4] = { NF(cb), NF(cb + 4), NF(cb + 8), NF(cb + 0xC) };
                const float mx[4] = { NF(cb + 0x10), NF(cb + 0x14), NF(cb + 0x18), NF(cb + 0x1C) };
                float h[4], c[4];
                for (uint32_t k = 0; k < 4; k++) {
                    h[k] = (mx[k] - mn[k]) * 0.5f;
                    const float acc = 0.5f * mx[k];
                    c[k] = acc + 0.5f * mn[k];
                }
                float t0c[4], p[4], amn[4], amx[4];
                gf_cb_xf(t0c, ms + 0x160, c[0], c[1], c[2]);
                for (uint32_t k = 0; k < 4; k++) { amn[k] = c[k]; amx[k] = c[k]; }
                gf_cb_xf(p, ms + 0x120, t0c[0], t0c[1], t0c[2]);
                gf_cb_merge(amn, amx, p);
                const uint32_t pva = (S32(ms) + 0x80) & ~15u;
                const float pvx = NF(pva), pvy = NF(pva + 4), pvz = NF(pva + 8);
                const int32_t nrec = (int32_t)S32(ms + 0x110);
                for (int32_t k = 0; k < nrec; k++) {
                    const uint32_t rv = ms + 0x40u * (uint32_t)k;
                    const float sc = NF(rv + 0x4C);
                    float x = t0c[0] - pvx, y = t0c[1] - pvy, z = t0c[2] - pvz;
                    x = x * sc; y = y * sc; z = z * sc;
                    x = x + pvx; y = y + pvy; z = z + pvz;
                    gf_cb_xf(p, rv + 0x10, x, y, z);
                    gf_cb_merge(amn, amx, p);
                }
                const float hh = h[0] * h[0] + h[1] * h[1];
                const float rr = sqrtf(fabsf(hh + h[2] * h[2]));
                const float g = NF(S32(ms) + 0x9C) * rr;
                float e[4];
                for (uint32_t k = 0; k < 4; k++) e[k] = h[k] + g;
                for (uint32_t k = 0; k < 3; k++) e[k] = gf_cb_min(rr, e[k]);
                e[3] = gf_cb_min(rr, e[3]);
                float lo[4], hi[4];
                for (uint32_t k = 0; k < 4; k++) { lo[k] = amn[k] - e[k]; hi[k] = amx[k] + e[k]; }
                for (uint32_t k = 0; k < 4; k++) lo[k] = gf_cb_min(mn[k], lo[k]);
                for (uint32_t k = 0; k < 4; k++) hi[k] = gf_cb_max(mx[k], hi[k]);
                for (uint32_t k = 0; k < 4; k++) emn[k] = gf_cb_min(emn[k], mn[k]);
                for (uint32_t k = 0; k < 4; k++) emx[k] = gf_cb_max(emx[k], mx[k]);
                for (uint32_t k = 0; k < 4; k++) smn[k] = gf_cb_min(smn[k], lo[k]);
                for (uint32_t k = 0; k < 4; k++) smx[k] = gf_cb_max(smx[k], hi[k]);
                gf_cb_q4(s4, mn, s5, 0x20);
                gf_cb_q4(s4 + 0x10, mx, s5, 0x30);
                int32_t d2, d4;
                gf_cb_exp(s4, lo, hi, s5, &d2, &d4);
                ra2 = (uint32_t)d2;
            }
            s4 += 0x20;
            key = v0 = gf_rm(S32(S32(cont) + 0x14))(cont, key, ra2, a3, t0, t1, t2, t3, tol, f13, f14, f15, f16, f17, f18, f19);
        }
        gf_cb_q4(C + 0x20, emn, s5, 0x20);   /* 0x5CBF80 */
        gf_cb_q4(C + 0x30, emx, s5, 0x30);
        {
            int32_t d2, d4;
            gf_cb_exp(C + 0x20, smn, smx, s5, &d2, &d4);
            ra2 = (uint32_t)d4;
        }
        if (!(n < 0x100)) {   /* 0x5CC850: ranks 0-255 in order */
            for (uint32_t k = 0; k < 0x100; k++) U8M(ch0 + 0x20 * k + 0x1F) = (uint8_t)k;
            ra2 = 0xFF;
            continue;
        }
        uint32_t A = S32(CB_ALLOC);
        const uint32_t size = ((n << 3) + 0x10) & ~0xFu;
        const uint32_t cur = S32(A + 0xC), nw = cur + size;
        uint32_t pb;
        ra2 = nw;
        if (S32(A + 0x18) < nw) pb = v0 = gf_rm(S32(S32(A) + 0x1C))(A, size, nw, a3, t0, t1, t2, t3, tol, f13, f14, f15, f16, f17, f18, f19);
        else { S32(A + 0xC) = nw; pb = v0 = cur; }
        for (uint32_t k = 0; k < n; k++) {
            S32(pb + 8 * k + 4) = k;
            S32(pb + 8 * k) = ra2 = S32(ch0 + 0x20 * k);
        }
        v0 = func_005CD2A0(pb, n, ra2, a3, t0, t1, t2, t3, tol, f13, f14, f15, f16, f17, f18, f19);
        {
            uint32_t k = 0;
            if (n >= 9) {
                do {
                    for (uint32_t j = 0; j < 8; j++) {
                        const uint32_t ix = S32(pb + 8 * (k + j) + 4);
                        U8M(ch0 + (ix << 5) + 0x1F) = (uint8_t)(k + j);
                        if (j == 7) ra2 = ix << 5;
                    }
                    k += 8;
                } while ((int32_t)k < (int32_t)n - 8);
            }
            for (; k < n; k++) U8M(ch0 + (S32(pb + 8 * k + 4) << 5) + 0x1F) = (uint8_t)k;
        }
        A = S32(CB_ALLOC);
        S32(A + 0xC) = pb;
        if (pb == S32(A + 0x14))
            v0 = ((gf_fn)mips_resolve_w(S32(S32(A) + 0x20), 0u, gf_cb_sgn(ra2), 0u))(A, pb, ra2, a3, t0, t1, t2, t3, tol, f13, f14, f15, f16, f17, f18, f19);
    }
#ifndef __sh__
    gf_cb_depth--;
#endif
    return v0;
}

/* func_005D46C0 (info, step, gravity, motions, n, off): Havok rigid-motion integration over n motions (motion = *motions[i]
 * + off; bin2asm unit, MW -O0 code, leaves 0x54CCD0 / 0x54F7E0 / 0x54F760 / 0x54F8E0 inlined). Per motion by type byte +8:
 * 7 skipped; 8 / other: linear velocity += gravity; 8 / 9 / other: velocity damping (1 - dt d, floored at 0); 8: world
 * angular momentum R (1 / invI) R^T w from the old rotation. Then: any |v|, |w| x / y / z not below the limits
 * D_00776C60 (NaN included) resets both to D_0076D680; old position / rotation saved (+0x50 / +0x70, time from the step);
 * |v| clamped to the table D_0081B710[+0xBC]; position += dt v; rotation integrated with the half-angle delta (|delta| ->
 * dt D_0081B710[+0xBD], at most 0.9, the cosine polynomial), renormalised (zero norm: zero quaternion), rotation matrix +
 * centre of mass; 8: w = R' invI R'^T L, both velocities clamped again (NaN: reset). Every 4th step (counter +9, slot 1
 * and counter reset every 16th, 255 sticks): the slot's energy maximum, then position / packed-rotation distance against
 * the info thresholds ([+0xBE] row) either counts the slot up (saturating at 64) or restarts it from the current state.
 * v0: min over the non-type-7 motions of max(slot counts) (0x7FFFFFFF if none). Same float operations in the same order
 * as the translation (madd: product rounded, then the sum; EE division / rsqrt saturation), fp-contract off.
 * g55 DR PROF: 1.44 ms/frame. */
#define MI_LIM  0x00776C60u   /* |v|, |w| limits (x y z w) */
#define MI_ZERO 0x0076D680u   /* reset vector */
#define MI_VMAX 0x0081B710u   /* max-velocity table, indexed by u8 */
#define MI_QB   0x00819880u   /* rotation packing bias (x y z w) */
#define MI_QS   0x00819890u   /* rotation packing scale */
static inline __attribute__((always_inline)) float gf_mi_c(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }
__attribute__((optimize("fp-contract=off")))
static inline __attribute__((always_inline)) float gf_ee_rsqrtf(float a, float b) {   /* mips2c dc_ee_rsqrtf */
    if (!(gf_fbits(b) & 0x7F800000u)) return gf_mi_c((gf_fbits(a) & 0x80000000u) | 0x7F7FFFFFu);
    const float q = a / sqrtf(fabsf(b));
    const uint32_t u = gf_fbits(q);
    return (u & 0x7F800000u) == 0x7F800000u ? gf_mi_c((u & 0x80000000u) | 0x7F7FFFFFu) : q;
}
static inline __attribute__((always_inline)) void gf_mi_reset(float *v) {
    for (uint32_t k = 0; k < 4; k++) v[k] = NF(MI_ZERO + 4 * k);
}
static inline __attribute__((always_inline)) uint32_t gf_mi_pb(float q, uint32_t k) {   /* 0x54F8E0 one byte */
    const float t = q * NF(MI_QS + 4 * k);
    return (gf_fbits(t + NF(MI_QB + 4 * k)) >> 6) & 0xFFu;
}
__attribute__((optimize("fp-contract=off")))
uint32_t __wrap_func_005D46C0(GF_ARGS) {
    int32_t best = 0x7FFFFFFF;
    uint32_t pp = a3;
    for (int32_t cnt = (int32_t)(t0 - 1u); cnt >= 0; cnt--, pp += 4) {
        const uint32_t M = S32(pp) + t1;
        const uint32_t ty = U8M(M + 8);
        if (ty == 7) continue;
        const float dt = NF(a1 + 8);
        float lin[4], ang[4], L[3] = { 0, 0, 0 };
        for (uint32_t k = 0; k < 4; k++) { lin[k] = NF(M + 0xD0 + 4 * k); ang[k] = NF(M + 0xE0 + 4 * k); }
        if (ty != 9 && ty != 6)
            for (uint32_t k = 0; k < 4; k++) lin[k] = lin[k] + NF(a2 + 4 * k);
        if (ty != 6) {
            float d = 1.0f - dt * NF(M + 0xB4);
            if (!(0.0f <= d)) d = 0.0f;
            for (uint32_t k = 0; k < 4; k++) lin[k] = lin[k] * d;
            d = 1.0f - dt * NF(M + 0xB8);
            if (!(0.0f <= d)) d = 0.0f;
            for (uint32_t k = 0; k < 4; k++) ang[k] = ang[k] * d;
        }
        if (ty == 8) {   /* 0x54F7E0, 1 / invI, 0x54F760 */
            float v[3];
            for (uint32_t j = 0; j < 3; j++) {
                const uint32_t c = M + 0x10 + 0x10 * j;
                const float s = ang[0] * NF(c) + ang[1] * NF(c + 4);
                v[j] = s + ang[2] * NF(c + 8);
            }
            for (uint32_t j = 0; j < 3; j++) v[j] = v[j] * gf_ee_divf(1.0f, NF(M + 0xC0 + 4 * j));
            for (uint32_t j = 0; j < 3; j++) {
                const uint32_t c = M + 0x10 + 4 * j;
                const float s = v[0] * NF(c) + v[1] * NF(c + 0x10);
                L[j] = s + v[2] * NF(c + 0x20);
            }
        }
        {
            const float l0 = NF(MI_LIM), l1 = NF(MI_LIM + 4), l2 = NF(MI_LIM + 8);
            if (!(fabsf(ang[0]) < l0 && fabsf(ang[1]) < l1 && fabsf(ang[2]) < l2 &&
                  fabsf(lin[0]) < l0 && fabsf(lin[1]) < l1 && fabsf(lin[2]) < l2)) { gf_mi_reset(lin); gf_mi_reset(ang); }
        }
        for (uint32_t k = 0; k < 4; k++) { NF(M + 0xD0 + 4 * k) = lin[k]; NF(M + 0xE0 + 4 * k) = ang[k]; }
        NF(M + 0x50) = NF(M + 0x60); NF(M + 0x54) = NF(M + 0x64); NF(M + 0x58) = NF(M + 0x68);
        NF(M + 0x5C) = NF(a1);
        {
            const float m = NF(MI_VMAX + 4 * U8M(M + 0xBC));
            const float s2 = lin[0] * lin[0] + lin[1] * lin[1], lsq = s2 + lin[2] * lin[2];
            if (!(lsq <= m * m)) {
                const float s = m * gf_ee_rsqrtf(1.0f, lsq);
                for (uint32_t k = 0; k < 4; k++) NF(M + 0xD0 + 4 * k) = lin[k] = lin[k] * s;
            }
        }
        float p[3];
        for (uint32_t k = 0; k < 3; k++) NF(M + 0x60 + 4 * k) = p[k] = NF(M + 0x60 + 4 * k) + dt * lin[k];
        const float p3 = NF(a1 + 0xC);
        NF(M + 0x6C) = p3;
        float q[4], dq[4];
        { const uint32_t qa = (M + 0x80) & ~15u; for (uint32_t k = 0; k < 4; k++) q[k] = NF(qa + 4 * k); }
        for (uint32_t k = 0; k < 4; k++) NF(M + 0x70 + 4 * k) = q[k];
        const float h = 0.5f * dt;
        for (uint32_t k = 0; k < 4; k++) dq[k] = h * ang[k];
        float x;
        {
            const float s2 = dq[0] * dq[0] + dq[1] * dq[1], qsq = s2 + dq[2] * dq[2];
            float lim = dt * NF(MI_VMAX + 4 * U8M(M + 0xBD));
            x = gf_mi_c(0x3ECF817Au) * qsq;   /* 4 / pi^2 */
            if (gf_mi_c(0x3F666666u) < lim) lim = gf_mi_c(0x3F666666u);
            const float l2 = lim * lim;
            float c = x;
            if (!(x <= l2)) {
                const float s = lim * gf_ee_rsqrtf(1.0f, x);
                for (uint32_t k = 0; k < 4; k++) NF(M + 0xE0 + 4 * k) = ang[k] = ang[k] * s;
                for (uint32_t k = 0; k < 4; k++) dq[k] = dq[k] * s;
                c = x = l2;
            }
            const float c2 = c * c, a = 1.0f - gf_mi_c(0x3F52ACB8u) * c, b = a - gf_mi_c(0x3E05A965u) * c2;
            dq[3] = b - c2 * (gf_mi_c(0x3D35E52Au) * c);
        }
        float n[4];
        {
            const float cx = dq[1] * q[2] - dq[2] * q[1], cy = dq[2] * q[0] - dq[0] * q[2], cz = dq[0] * q[1] - dq[1] * q[0];
            const float d2 = dq[0] * q[0] + dq[1] * q[1], dot = d2 + dq[2] * q[2];
            const float ax = cx + dq[3] * q[0], ay = cy + dq[3] * q[1], az = cz + dq[3] * q[2];
            n[0] = ax + q[3] * dq[0]; n[1] = ay + q[3] * dq[1]; n[2] = az + q[3] * dq[2];
            n[3] = dq[3] * q[3] - dot;
        }
        {
            const float s01 = n[0] * n[0] + n[1] * n[1], s = n[2] * n[2] + s01, nsq = s + n[3] * n[3];
            const float inv = nsq == 0.0f ? 0.0f : gf_ee_rsqrtf(1.0f, nsq);
            const float ang2 = gf_mi_c(0x40490FDBu) * sqrtf(fabsf(x));
            for (uint32_t k = 0; k < 4; k++) n[k] = n[k] * inv;
            NF(M + 0xA0) = dq[0] + dq[0]; NF(M + 0xA4) = dq[1] + dq[1]; NF(M + 0xA8) = dq[2] + dq[2];
            NF(M + 0xAC) = ang2;
            for (uint32_t k = 0; k < 4; k++) NF(M + 0x80 + 4 * k) = n[k];
        }
        float R[12];   /* 0x54CCD0: columns (x y z) at +0x10 / +0x20 / +0x30 */
        {
            const float x2 = n[0] + n[0], z2 = n[2] + n[2], y2 = n[1] + n[1];
            const float xx = x2 * n[0], xy = y2 * n[0], xz = z2 * n[0], yy = y2 * n[1], yz = z2 * n[1], zz = z2 * n[2];
            const float xw = x2 * n[3], yw = y2 * n[3], zw = z2 * n[3];
            R[0] = 1.0f - (yy + zz); R[1] = xy + zw; R[2] = xz - yw;
            R[3] = xy - zw; R[4] = 1.0f - (xx + zz); R[5] = yz + xw;
            R[6] = xz + yw; R[7] = yz - xw; R[8] = 1.0f - (xx + yy);
            for (uint32_t j = 0; j < 3; j++) {
                for (uint32_t k = 0; k < 3; k++) NF(M + 0x10 + 0x10 * j + 4 * k) = R[3 * j + k];
                S32(M + 0x1C + 0x10 * j) = 0;
            }
        }
        {
            const float c0 = NF(M + 0x90), c1 = NF(M + 0x94), c2 = NF(M + 0x98);
            for (uint32_t k = 0; k < 3; k++) {
                const float s = c0 * R[k] + c1 * R[3 + k];
                NF(M + 0x40 + 4 * k) = p[k] - (s + c2 * R[6 + k]);
            }
            NF(M + 0x4C) = p3 - 0.0f;
        }
        if (ty == 8) {   /* 0x54F7E0, invI, 0x54F760; clamps */
            float u[3];
            for (uint32_t j = 0; j < 3; j++) {
                const float s = L[0] * R[3 * j] + L[1] * R[3 * j + 1];
                u[j] = (s + L[2] * R[3 * j + 2]) * NF(M + 0xC0 + 4 * j);
            }
            for (uint32_t j = 0; j < 3; j++) {
                const float s = u[0] * R[j] + u[1] * R[3 + j];
                ang[j] = s + u[2] * R[6 + j];
            }
            ang[3] = 0.0f;
            for (uint32_t k = 0; k < 3; k++) NF(M + 0xE0 + 4 * k) = ang[k];
            S32(M + 0xEC) = 0;
            const float ml = NF(MI_VMAX + 4 * U8M(M + 0xBC)), ma = NF(MI_VMAX + 4 * U8M(M + 0xBD));
            const float l01 = lin[0] * lin[0] + lin[1] * lin[1], lsq = l01 + lin[2] * lin[2];
            const float a01 = ang[0] * ang[0] + ang[1] * ang[1], asq = a01 + ang[2] * ang[2];
            if (!(lsq <= ml * ml)) {
                const float s = ml * gf_ee_rsqrtf(1.0f, lsq);
                for (uint32_t k = 0; k < 4; k++) lin[k] = lin[k] * s;
                if (lsq != lsq) gf_mi_reset(lin);
                for (uint32_t k = 0; k < 4; k++) NF(M + 0xD0 + 4 * k) = lin[k];
            }
            if (!(asq <= ma * ma)) {
                const float s = ma * gf_ee_rsqrtf(1.0f, asq);
                for (uint32_t k = 0; k < 4; k++) ang[k] = ang[k] * s;
                if (asq != asq) gf_mi_reset(ang);
                for (uint32_t k = 0; k < 4; k++) NF(M + 0xE0 + 4 * k) = ang[k];
            }
        }
        const uint32_t c = U8M(M + 9) + 1u;
        U8M(M + 9) = (uint8_t)c;
        if (!(c & 3)) {
            uint32_t slot = 0;
            if (!(c & 15)) {
                if (c == 256) { U8M(M + 9) = 255; slot = 2; }
                else { U8M(M + 9) = 0; slot = 1; }
            }
            if (slot < 2) {
                float d = NF(M + 0xB0);
                if (1.0f < d) d = 1.0f;
                const uint32_t S = M + 0xF0 + 0x10 * slot;
                const float a01 = ang[0] * ang[0] + ang[1] * ang[1], asq = a01 + ang[2] * ang[2];
                const float l01 = lin[0] * lin[0] + lin[1] * lin[1], lsq = l01 + lin[2] * lin[2];
                const float e = lsq + asq * (d * d);
                if (NF(S + 0xC) <= e) NF(S + 0xC) = e;
                const uint32_t P = a0 + 28u * U8M(M + 0xBE) + 100u;
                const float dx = NF(S) - p[0], dy = NF(S + 4) - p[1], dz = NF(S + 8) - p[2];
                const float d01 = dx * dx + dy * dy;
                int keep = d01 + dz * dz <= NF(P + 4 * slot + 0x10);
                if (keep) {
                    const uint32_t pk = S32(M + 0x110 + 4 * slot);
                    const float sc = gf_mi_c(0x3C0CCCCDu);
                    const float ex = sc * (float)(int32_t)((pk & 255u) - 128u) - n[0];
                    const float ey = sc * (float)(int32_t)((pk >> 8 & 255u) - 128u) - n[1];
                    const float ez = sc * (float)(int32_t)((pk >> 16 & 255u) - 128u) - n[2];
                    const float ew = sc * (float)(int32_t)((pk >> 24) - 128u) - n[3];
                    const float e01 = ex * ex + ey * ey, e2 = ez * ez + e01;
                    keep = e2 + ew * ew <= gf_mi_c((uint32_t)S16(P + 2 * slot + 0x18) << 16);
                }
                const uint32_t A = M + 0xA + 2 * slot, hb = (uint32_t)U8M(a0 + slot + 293) << 14, cur = S16(A) & 127u;
                if (keep) S16(A) = (uint16_t)(((cur + 1u) - (cur >> 6)) | (cur << 7) | hb);
                else {
                    S16(A) = (uint16_t)((cur << 7) | hb);
                    const uint32_t pa = (M + 0x60) & ~15u;
                    const uint32_t w0 = S32(pa), w1 = S32(pa + 4), w2 = S32(pa + 8);
                    S32(S) = w0; S32(S + 4) = w1; S32(S + 8) = w2; S32(S + 0xC) = 0;
                    S32(M + 0x110 + 4 * slot) = gf_mi_pb(n[0], 0) | gf_mi_pb(n[1], 1) << 8 | gf_mi_pb(n[2], 2) << 16 |
                                                gf_mi_pb(n[3], 3) << 24;
                }
            }
        }
        {
            const int32_t a = (int32_t)(S16(M + 0xC) & 127u), b = (int32_t)(S16(M + 0xA) & 127u), m = a < b ? b : a;
            if (!(best < m)) best = m;
        }
    }
    return (uint32_t)best;
}

/* func_00636AB0 (-, entities, n, world, done): Havok broadphase update of n entities (bin2asm unit, MW -O0). n == 0:
 * nothing. From the stack allocator D_00872F58 (bump, vtable +0x1C when full): the added / removed pair arrays
 * (capacity world+0x2FC, "not owned" flag), n AABBs (0x20 each) and n handle pointers. Per entity: handle = +0x24; a
 * stale quantised AABB (max.x < min.x unsigned) is refreshed by 0x5CABB0(world+0x6C, &entity, 1); min = +0x30 - (byte
 * +0x3C << +0x3F), max = +0x40 + (byte +0x4C << +0x3F). Broadphase (world+0x54) vtable +0x34 (handles, AABBs, n, added,
 * removed), inside 0x6153C0 / 0x6153D0 when its +0x10 is set; the AABB / handle blocks go back to the allocator (vtable
 * +0x20 at the block start). Pairs: 0x5838C0 (both lists), the done byte waited for (1 / 2) when it is 0; then
 * 0x5F38D0, 0x583840 (removed), task D_00872F64 vtable +0x68 (added << 10) and either its +4 = 1 or 0x583770 (added,
 * world+0x70 + 8), 0x5F38E0; the pair arrays freed (allocator, then 0x552AF0 when owned). The hkMonitorStream timer
 * entries (D_00872F68 with room: mfc0 of the cycle counter, a trap in the translation) are reproduced up to the trap.
 * Every call gets the translation's register values (a0-t3 as left by the preceding code, a2 hi at the wide +0x20
 * sites); host build: the frame from the harness' h_frame, as the translation's. v0: the translation's last value.
 * g55 DR PROF: 1.24 ms/frame. */
#define BU_ALLOC 0x00872F58u
#define BU_MON   0x00872F68u
#define BU_TASK  0x00872F64u
void mips_trap_insn(const char *insn, const char *fn);
#ifndef __sh__
unsigned char *h_frame(unsigned);
#endif
uint32_t func_006153C0(GF_ARGS); uint32_t func_006153D0(GF_ARGS); uint32_t func_005838C0(GF_ARGS);
uint32_t func_005F38D0(GF_ARGS); uint32_t func_005F38E0(GF_ARGS); uint32_t func_00583840(GF_ARGS);
uint32_t func_00583770(GF_ARGS); uint32_t func_00552AF0(GF_ARGS); uint32_t func_005CABB0(GF_ARGS);
static __attribute__((noinline, cold)) uint32_t gf_bu_trap(uint32_t at, uint32_t tag, uint32_t tag2) {
    S32(at) = tag;
    if (tag2) S32(at + 0xC) = tag2;
    mips_trap_insn("mfc0", "func_00636AB0");
    return 0;
}
#define BU_F f12, f13, f14, f15, f16, f17, f18, f19
#define BU_MONCHK(tag) do { const uint32_t m_ = S32(BU_MON); if (S32(m_ + 4) < S32(m_ + 0xC)) return gf_bu_trap(S32(m_ + 4), tag, 0); } while (0)
#define BU_ALLOC_(dst, sz) do { const uint32_t A_ = S32(BU_ALLOC), c_ = S32(A_ + 0xC); ra0 = A_; ra1 = (sz); ra2 = c_ + ra1; \
    if (S32(A_ + 0x18) < ra2) dst = gf_rm(S32(S32(A_) + 0x1C))(A_, ra1, ra2, ra3, rt0, rt1, t2, t3, BU_F); \
    else { S32(A_ + 0xC) = ra2; dst = c_; } } while (0)
#define BU_FREE(p) do { const uint32_t A_ = S32(BU_ALLOC); ra0 = A_; S32(A_ + 0xC) = (p); \
    if ((p) == S32(A_ + 0x14)) { ra1 = (p); \
        v0 = ((gf_fn)mips_resolve_w(S32(S32(A_) + 0x20), 0u, gf_cb_sgn(ra2), 0u))(A_, ra1, ra2, ra3, rt0, rt1, t2, t3, BU_F); } } while (0)
#define BU_HFREE(arr) do { ra0 = S32((arr) + 8); if (!(ra0 & 0x80000000u)) { ra0 = S32(BU_ALLOC); ra3 = 0x16; ra1 = S32(arr); \
    ra2 = (S32((arr) + 8) & 0x3FFFFFFFu) << 3; v0 = func_00552AF0(ra0, ra1, ra2, ra3, rt0, rt1, t2, t3, BU_F); } } while (0)
uint32_t __wrap_func_00636AB0(GF_ARGS) {
#ifdef __sh__
    uint8_t fr_[0x110] __attribute__((aligned(16)));
    const uint32_t sp = (uint32_t)(uintptr_t)fr_;
#else
    const uint32_t sp = (uint32_t)(uintptr_t)h_frame(336);
#endif
    const uint32_t s7 = t0, s6 = a1, s4 = a2, s3 = a3, ad = sp + 0xD0, rm = sp + 0xC0;
    uint32_t v0 = 0, ra0, ra1, ra2, ra3 = a3, rt0 = t0, rt1 = t1;
    if (s4 == 0) return 0;
    { const uint32_t m = S32(BU_MON); if (S32(m + 4) < S32(m + 0xC)) return gf_bu_trap(S32(m + 4), 0x00779908u, 0x00779918u); }
    uint32_t s2 = S32(s3 + 0x2FC);
    S32(ad) = 0; S32(ad + 4) = 0; S32(ad + 8) = 0x80000000u;
    BU_ALLOC_(v0, ((s2 << 3) + 0x10) & ~15u);
    S32(ad) = v0; S32(ad + 8) = s2 | 0x80000000u; S32(ad + 0xC) = S32(ad);
    const uint32_t s0 = S32(s3 + 0x2FC);
    S32(rm) = 0; S32(rm + 4) = 0; S32(rm + 8) = 0x80000000u;
    BU_ALLOC_(v0, ((s0 << 3) + 0x10) & ~15u);
    S32(rm) = v0; S32(rm + 8) = s0 | 0x80000000u; S32(rm + 0xC) = S32(rm);
    BU_ALLOC_(v0, ((s4 << 5) + 0x10) & ~15u);
    s2 = v0;
    BU_ALLOC_(v0, ((s4 << 2) + 0x10) & ~15u);
    const uint32_t s5 = v0;
    {
        uint32_t pl = s6, ph = s5, s1 = s2;
        for (int32_t fp = (int32_t)(s4 - 1u); fp >= 0; fp--, pl += 4, ph += 4, s1 += 0x20) {
            const uint32_t e = S32(pl), c = e + 0x10;
            S32(sp + 0x10C) = e;
            S32(ph) = c + 0x14;
            if (S32(e + 0x40) < S32(e + 0x30))
                v0 = func_005CABB0(S32(s3 + 0x6C), sp + 0x10C, 1, ra3, rt0, rt1, t2, t3, BU_F);
            const uint32_t sh = U8M(c + 0x2F) & 31u;
            S32(s1) = S32(c + 0x20) - ((uint32_t)U8M(c + 0x2C) << sh);
            S32(s1 + 4) = S32(c + 0x24) - ((uint32_t)U8M(c + 0x2D) << sh);
            S32(s1 + 8) = S32(c + 0x28) - ((uint32_t)U8M(c + 0x2E) << sh);
            rt0 = (uint32_t)U8M(c + 0x3C) << sh; ra2 = (uint32_t)U8M(c + 0x3D) << sh; ra0 = U8M(c + 0x3E);
            ra3 = S32(c + 0x30) + rt0; ra1 = S32(c + 0x34) + ra2; v0 = S32(c + 0x38) + (ra0 << sh);
            S32(s1 + 0x10) = ra3; S32(s1 + 0x14) = ra1; S32(s1 + 0x18) = v0;
        }
    }
    { const uint32_t m = S32(BU_MON); ra1 = m; if (S32(m + 4) < S32(m + 0xC)) return gf_bu_trap(S32(m + 4), 0x00779928u, 0); v0 = 0; }
    ra0 = S32(s3 + 0x54);
    if ((v0 = S32(ra0 + 0x10)) != 0) v0 = func_006153C0(ra0, ra1, ra2, ra3, rt0, rt1, t2, t3, BU_F);
    ra0 = S32(s3 + 0x54); ra1 = s5; ra2 = s2; ra3 = s4; rt0 = ad; rt1 = rm;
    v0 = gf_rm(S32(S32(ra0) + 0x34))(ra0, ra1, ra2, ra3, rt0, rt1, t2, t3, BU_F);
    ra0 = S32(s3 + 0x54);
    if (S32(ra0 + 0x10)) v0 = func_006153D0(ra0, ra1, ra2, ra3, rt0, rt1, t2, t3, BU_F);
    BU_FREE(s5);
    BU_FREE(s2);
    if ((int32_t)(S32(ad + 4) + S32(rm + 4)) > 0) {
        { const uint32_t m = S32(BU_MON); if (S32(m + 4) < S32(m + 0xC)) return gf_bu_trap(S32(m + 4), 0x00779938u, 0); }
        v0 = func_005838C0(ad, rm, ra2, ra3, rt0, rt1, t2, t3, BU_F);
    }
    if (s7 != 0 && S8(s7) == 0) {
        { const uint32_t m = S32(BU_MON); ra2 = m; if (S32(m + 4) < S32(m + 0xC)) return gf_bu_trap(S32(m + 4), 0x008279D0u, 0); }
        while (S8(s7) != 1 && S8(s7) != 2) {}
        { const uint32_t m = S32(BU_MON); ra2 = m; if (S32(m + 4) < S32(m + 0xC)) return gf_bu_trap(S32(m + 4), 0x008182D8u, 0); }
    }
    if ((int32_t)(S32(ad + 4) + S32(rm + 4)) > 0) {
        BU_MONCHK(0x008279B8u);
        v0 = func_005F38D0(s3, S32(S32(s6) + 0xB8), ra2, ra3, rt0, rt1, t2, t3, BU_F);
        ra2 = S32(rm + 4);
        v0 = func_00583840(S32(s3 + 0x58), S32(rm), ra2, ra3, rt0, rt1, t2, t3, BU_F);
        const uint32_t o = S32(BU_TASK);
        ra2 = S32(ad + 4) << 10;
        v0 = gf_rm(S32(S32(o) + 0x68))(sp + 0xEC, o, ra2, ra3, rt0, rt1, t2, t3, BU_F);
        if (S8(sp + 0xEC) == 0) {
            S32(o + 4) = 1;
            v0 = func_005F38E0(s3, S32(S32(s6) + 0xB8), ra2, ra3, rt0, rt1, t2, t3, BU_F);
        } else {
            BU_MONCHK(0x008279A8u);
            ra3 = S32(s3 + 0x70);
            if (ra3) ra3 += 8;
            ra2 = S32(ad + 4);
            v0 = func_00583770(S32(s3 + 0x58), S32(ad), ra2, ra3, rt0, rt1, t2, t3, BU_F);
            v0 = func_005F38E0(s3, S32(S32(s6) + 0xB8), ra2, ra3, rt0, rt1, t2, t3, BU_F);
        }
    }
    { const uint32_t m = S32(BU_MON); ra2 = m; if (S32(m + 4) < S32(m + 0xC)) return gf_bu_trap(S32(m + 4), 0x00779948u, 0); }
    ra1 = S32(rm + 0xC);
    BU_FREE(ra1);
    BU_HFREE(rm);
    ra1 = S32(ad + 0xC);
    BU_FREE(ra1);
    BU_HFREE(ad);
    (void)ra0;
    return v0;
}

/* ---- 0x1F2890 (game, out, from, to, layer): the game's ray, closest hit; 12-13 an update, most from around the player and
 * most of them (5 of 6) without a hit, which returns 0 and writes nothing. A box around the first of them is asked once: the
 * broadphase objects in it, and for a stage part (hkpMoppBvTreeShape) its triangles in it. A later ray inside the box, with
 * the broadphase's lists unchanged (dc_sw_key), hits nothing when every object in its way is let through by the filter, or is
 * such a stage part and the ray passes all its triangles by. Anything else takes the original. All tests err to that side:
 *   objects  key ranges widened by 1.5 steps; filter, shape and transform are read again for each ray
 *   tree     the box walk 0x592350 finds every leaf that a ray inside the box can reach
 *   triangle the side test of 0x59F660 (same operations: the original's own miss), the triangle's box, or the edge test
 *            with 100 times the original's tolerance */
#define RB_PASS a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19
#define RB_OBJ 24
#define RB_TRI 48
#define RB_MOPP 4
#define RB_GROW 2.1f       /* the box: the ray's own and this much to every side */
#define RB_LONG 3.0f       /* a longer ray does not make a box */
typedef struct { float v[3][3], n[3], d, lo[3], hi[3], lim; } rb_tri;
static struct {
    float lo[3], hi[3];              /* broadphase units */
    uint32_t n, nt, nm;
    struct { uint32_t c; int32_t m; float lo[3], hi[3]; } o[RB_OBJ];
    struct { uint32_t shape, first, n; uint32_t t[15]; } m[RB_MOPP];
    rb_tri t[RB_TRI];
    float last[3], home[3];          /* the last ray's start; where a box was of use */
    uint32_t uses, good, bad;
} rb;
uint32_t __real_func_001F2890(GF_ARGS);
uint32_t func_00592350(GF_ARGS);
void dc_px_see(uint32_t sap, uint32_t lay);
#define RB_MOPP_VT 0x0085F620u   /* ray 0x592BF0, box walk 0x592350 */
#define RB_TRI_VT 0x0085FA00u    /* ray 0x59FF00 / 0x59F660 */
static int rb_near(const float *a, const float *b, float d) {
    return __builtin_fabsf(a[0] - b[0]) < d && __builtin_fabsf(a[1] - b[1]) < d && __builtin_fabsf(a[2] - b[2]) < d;
}
/* p in the space of transform t, as gf_rc_point */
__attribute__((optimize("fp-contract=off")))
static void rb_point(float *o, const float *p, uint32_t t) {
    const float dx = p[0] - F32M(t + 0x30), dy = p[1] - F32M(t + 0x34), dz = p[2] - F32M(t + 0x38);
    for (uint32_t r = 0; r < 3; r++) {
        const float x = dx * F32M(t + 0x10 * r), y = dy * F32M(t + 0x10 * r + 4);
        const float acc = x + y;
        o[r] = acc + dz * F32M(t + 0x10 * r + 8);
    }
}
__attribute__((optimize("fp-contract=off")))
static int rb_tri_miss(const rb_tri *t, const float *a, const float *b, const float *lo, const float *hi) {
    if (hi[0] < t->lo[0] || lo[0] > t->hi[0] || hi[1] < t->lo[1] || lo[1] > t->hi[1] || hi[2] < t->lo[2] || lo[2] > t->hi[2]) return 1;
    const float ax = t->n[0] * a[0] + t->n[1] * a[1], bx = t->n[0] * b[0] + t->n[1] * b[1];
    const float fa = (ax + t->n[2] * a[2]) - t->d, fb = (bx + t->n[2] * b[2]) - t->d;
    if ((fa > 0.0f && fb > 0.0f) || (fa < 0.0f && fb < 0.0f)) return 1;
    const float den = fa - fb;
    if (den == 0.0f) return 0;
    const float k = fa / den;
    float p[3], e[3][3];
    for (int i = 0; i < 3; i++) p[i] = a[i] + (b[i] - a[i]) * k;
    for (int j = 0; j < 3; j++) for (int i = 0; i < 3; i++) e[j][i] = t->v[j][i] - p[i];
    for (int j = 0; j < 3; j++) {
        const float *u = e[j], *w = e[j == 2 ? 0 : j + 1];
        const float g = (u[1] * w[2] - u[2] * w[1]) * t->n[0] + (u[2] * w[0] - u[0] * w[2]) * t->n[1] + (u[0] * w[1] - u[1] * w[0]) * t->n[2];
        if (g < t->lim) return 1;
    }
    return 0;
}
/* 1: the ray hits nothing */
static int rb_miss(uint32_t sw, const float *a, const float *b, uint32_t lay) {
    float lo[3], hi[3];
    for (uint32_t k = 0; k < 3; k++) {
        const float of = F32M(sw + 0x40 + 4 * k), sc = F32M(sw + 0x60 + 4 * k), x = (a[k] + of) * sc, y = (b[k] + of) * sc;
        lo[k] = x < y ? x : y; hi[k] = x < y ? y : x;
        if (!(lo[k] >= rb.lo[k] && hi[k] <= rb.hi[k])) return 0;
    }
    for (uint32_t i = 0; i < rb.n; i++) {
        if (hi[0] < rb.o[i].lo[0] || lo[0] > rb.o[i].hi[0] || hi[1] < rb.o[i].lo[1] || lo[1] > rb.o[i].hi[1]
            || hi[2] < rb.o[i].lo[2] || lo[2] > rb.o[i].hi[2]) continue;
        const uint32_t c = rb.o[i].c, shape = S32(c);
        if (!shape || !(uint8_t)__wrap_func_001EF830(0, lay, S32(c + 0x1C))) continue;
        if (rb.o[i].m < 0) return 0;
        const uint32_t m = (uint32_t)rb.o[i].m, t = S32(c + 8);
        if (rb.m[m].shape != shape) return 0;
        for (uint32_t k = 0; k < 15; k++) if (S32(t + 4 * k) != rb.m[m].t[k]) return 0;
        float p[3], q[3], l[3], h[3];
        rb_point(p, a, t); rb_point(q, b, t);
        for (uint32_t k = 0; k < 3; k++) { l[k] = p[k] < q[k] ? p[k] : q[k]; h[k] = p[k] < q[k] ? q[k] : p[k]; }
        const rb_tri *T = rb.t + rb.m[m].first;
        for (uint32_t k = rb.m[m].n; k; k--, T++) if (!rb_tri_miss(T, p, q, l, h)) return 0;
    }
    return 1;
}
/* the triangles of collidable c in the world box lo / hi: index of the stage part, or -1 */
__attribute__((optimize("fp-contract=off")))
static int32_t rb_mopp(uint32_t c, const float *lo, const float *hi) {
    const uint32_t shape = S32(c), t = S32(c + 8), m = rb.nm;
    if (m >= RB_MOPP || S32(shape) != RB_MOPP_VT || !S32(shape + 0x34)) return -1;
#ifdef __sh__
    uint32_t w[8 + 4 + RB_TRI] __attribute__((aligned(16)));   /* box, hkArray (+ overflow word), its keys */
    uint8_t buf[0x200] __attribute__((aligned(16)));
#else
    static uint32_t w[8 + 4 + RB_TRI] __attribute__((aligned(16)));   /* host test: below 4 GiB */
    static uint8_t buf[0x200] __attribute__((aligned(16)));
#endif
    float ce[3], p[3];
    for (int k = 0; k < 3; k++) ce[k] = (lo[k] + hi[k]) * 0.5f;
    rb_point(p, ce, t);
    for (uint32_t r = 0; r < 3; r++) {
        float e = 0.05f;
        for (uint32_t k = 0; k < 3; k++) e += (hi[k] - lo[k]) * 0.5f * __builtin_fabsf(F32M(t + 0x10 * r + 4 * k));
        ((gf_f32a *)w)[r] = p[r] - e; ((gf_f32a *)w)[4 + r] = p[r] + e;
    }
    w[3] = w[7] = 0;
    w[8] = (uint32_t)(uintptr_t)(w + 12); w[9] = 0; w[10] = GF_MQ_FIXED | RB_TRI; w[11] = 0;
    const uint32_t wa = (uint32_t)(uintptr_t)w;
    func_00592350(shape, wa, wa + 32, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    __asm__ volatile("" : : : "memory");
    const uint32_t n = w[9], ctr = S32(shape + 0x34) + 0x10;
    if (w[11] || rb.nt + n > RB_TRI) return -1;
    rb_tri *T = rb.t + rb.nt;
    for (uint32_t i = 0; i < n; i++, T++) {
        const uint32_t s = gf_rm(S32(S32(ctr) + 0x1C))(ctr, w[12 + i], (uint32_t)(uintptr_t)buf, w[12 + i], 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        if (S32(s) != RB_TRI_VT) return -1;
        for (uint32_t j = 0; j < 3; j++) for (uint32_t k = 0; k < 3; k++) T->v[j][k] = F32M(s + 0x20 + 16 * j + 4 * k);
        /* normal and distance as 0x59F660 */
        const float ax = T->v[1][0] - T->v[0][0], ay = T->v[1][1] - T->v[0][1], az = T->v[1][2] - T->v[0][2];
        const float bx = T->v[2][0] - T->v[0][0], by = T->v[2][1] - T->v[0][1], bz = T->v[2][2] - T->v[0][2];
        const float p0 = ay * bz, p1 = az * bx, p2 = ax * by;
        T->n[0] = p0 - az * by; T->n[1] = p1 - ax * bz; T->n[2] = p2 - ay * bx;
        const float d0 = T->v[0][0] * T->n[0], d1 = T->v[0][1] * T->n[1], ds = d0 + d1;
        T->d = ds + T->v[0][2] * T->n[2];
        float sz = 0.0f;
        for (uint32_t k = 0; k < 3; k++) {
            float l = T->v[0][k], h = l;
            for (uint32_t j = 1; j < 3; j++) { const float x = T->v[j][k]; if (x < l) l = x; if (x > h) h = x; }
            T->lo[k] = l; T->hi[k] = h; sz += h - l;
        }
        const float n2 = T->n[0] * T->n[0] + T->n[1] * T->n[1] + T->n[2] * T->n[2], mg = 0.05f + 1e-3f * sz;
        for (uint32_t k = 0; k < 3; k++) { T->lo[k] -= mg; T->hi[k] += mg; }
        T->lim = -(0.01f * n2 + 1e-5f * (sz + 1.0f) * (sz + 1.0f) * __builtin_sqrtf(n2) + 1e-6f);
    }
    rb.m[m].shape = shape; rb.m[m].first = rb.nt; rb.m[m].n = n;
    for (uint32_t k = 0; k < 15; k++) rb.m[m].t[k] = S32(t + 4 * k);
    rb.nt += n; rb.nm = m + 1;
    return (int32_t)m;
}
static void rb_build(uint32_t sw, const float *a, const float *b, uint32_t lay) {
    float lo[3], hi[3];
    uint32_t ql[3], qh[3];
    if (sw_last.busy || sw_last.n != S32(sw + 0xA4) || sw_last.d != S32(sw + 0xAC)) return;
    for (uint32_t k = 0; k < 3; k++) {
        if (!(__builtin_fabsf(a[k] - b[k]) < RB_LONG)) return;
        lo[k] = (a[k] < b[k] ? a[k] : b[k]) - RB_GROW; hi[k] = (a[k] < b[k] ? b[k] : a[k]) + RB_GROW;
        const float of = F32M(sw + 0x40 + 4 * k), sc = F32M(sw + 0x60 + 4 * k);
        rb.lo[k] = (lo[k] + of) * sc; rb.hi[k] = (hi[k] + of) * sc;
        if (!(rb.lo[k] > 16.0f && rb.hi[k] < 65500.0f)) return;   /* keys are clamped at the world's borders */
        ql[k] = (uint32_t)(int32_t)rb.lo[k] - 4u; qh[k] = (uint32_t)(int32_t)rb.hi[k] + 5u;
    }
    sw_box = 2;   /* one box for each state of the lists */
    if (rb.uses < 2) { if (++rb.bad > 3) { rb.good = 0; if (rb.bad & 7) return; } } else rb.bad = 0;
    rb.uses = 0; rb.n = rb.nt = rb.nm = 0;
    /* the marks of the last start point (low nibble: the object's range holds it) with the ends inside the box in the
     * high nibble, as the ray's walk leaves them there; then back again */
    const uint32_t bytes = (uint32_t)(uintptr_t)sw_bytes;
    for (uint32_t k = 0; k < 3; k++) {
        for (uint32_t e = sw_last.ep[k], w; ((w = S32(e)) & 0xFFFFu) <= qh[k] && w >> 16; e += 4) U8M(bytes + (w >> 16)) |= (uint8_t)(0x10u << k);
        for (uint32_t e = sw_last.ep[k] - 4, w; ((w = S32(e)) & 0xFFFFu) >= ql[k] && w >> 16; e -= 4) U8M(bytes + (w >> 16)) |= (uint8_t)(0x10u << k);
    }
    uint32_t ok = 1;
    const uint32_t recs = S32(sw + 0xA0), nb = S32(sw + 0xA4);
    for (uint32_t s = 0; s < nb && ok; s += 4) {
        if (!(((S32(bytes + s) & 0x70707070u) + 0x10101010u) & 0x80808080u)) continue;
        for (uint32_t id = s; id < s + 4 && id < nb; id++) {
            if (!id || (U8M(bytes + id) & 0x70u) != 0x70u) continue;
            const uint32_t r = recs + (id << 4), h = S32(r + 0xC);
            if (h & 1) continue;
            if (rb.n == RB_OBJ) { ok = 0; break; }
            static const uint8_t fl[3] = { 8, 0, 2 }, fh[3] = { 0xA, 4, 6 };
            const uint32_t i = rb.n++;
            for (uint32_t k = 0; k < 3; k++) {
                const uint32_t d = S32(sw + 0xAC + 12 * k);
                rb.o[i].lo[k] = (float)(int32_t)S16(d + 4u * S16(r + fl[k])) - 1.5f;
                rb.o[i].hi[k] = (float)(int32_t)S16(d + 4u * S16(r + fh[k])) + 1.5f;
            }
            rb.o[i].c = h + (uint32_t)(int32_t)S8(h + 5);
            rb.o[i].m = -1;
        }
    }
    for (uint32_t k = 0; k < 3; k++) {
        for (uint32_t e = sw_last.ep[k], w; ((w = S32(e)) & 0xFFFFu) <= qh[k] && w >> 16; e += 4) { const uint32_t p = bytes + (w >> 16); U8M(p) = (uint8_t)((U8M(p) & 15u) * 0x11u); }
        for (uint32_t e = sw_last.ep[k] - 4, w; ((w = S32(e)) & 0xFFFFu) >= ql[k] && w >> 16; e -= 4) { const uint32_t p = bytes + (w >> 16); U8M(p) = (uint8_t)((U8M(p) & 15u) * 0x11u); }
    }
    if (!ok) return;
    for (uint32_t i = 0; i < rb.n; i++) {
        const uint32_t c = rb.o[i].c;
        if (S32(c) && (uint8_t)__wrap_func_001EF830(0, lay, S32(c + 0x1C))) rb.o[i].m = rb_mopp(c, lo, hi);
    }
    sw_box = 1;
}
uint32_t __wrap_func_001F2890(GF_ARGS) {
    const uint32_t world = S32(a0), sw = world ? S32(world + 0x54) : 0, flt = world ? S32(world + 0x70) : 0;
    /* only with the game's own filter (0x587280) */
    if (!sw || !flt) return __real_func_001F2890(RB_PASS);
    { const uint32_t jt = S32(S32(flt + 0x14) + 0xC); if (!GF_IS(jt, func_001F3360, 0x001F3360u)) return __real_func_001F2890(RB_PASS); }
    float a[3], b[3];
    for (uint32_t k = 0; k < 3; k++) { a[k] = F32M(a2 + 4 * k); b[k] = F32M(a3 + 4 * k); }
    if (dc_px_on) dc_px_see(sw, t0);
    if (sw_box == 1 && dc_sw_key == sw && sw_last.n == S32(sw + 0xA4) && rb_miss(sw, a, b, t0)) {
        rb.uses++; rb.good = 1;
        for (uint32_t k = 0; k < 3; k++) rb.home[k] = rb.last[k] = a[k];
        return 0;
    }
    const uint32_t v = __real_func_001F2890(RB_PASS);
    if (dc_sw_key == sw && !sw_box && ((rb.good && rb_near(a, rb.home, 3.0f)) || rb_near(a, rb.last, 1.0f))) rb_build(sw, a, b, t0);
    for (uint32_t k = 0; k < 3; k++) rb.last[k] = a[k];
    return v;
}
