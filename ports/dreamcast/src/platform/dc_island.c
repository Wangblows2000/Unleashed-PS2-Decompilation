/* Drivers of the physics step (ld --wrap, Makefile GAME_WRAPS), exact natives; host test tests/asm_c/test_cast.sh.
 * 0x5DE980 (simulation, step): step info of the world, then every active island: motions (0x5D46C0) and boxes (0x5CABB0), or
 *   the solver (0x5C8470) when it has constraints; quiet islands may go to sleep, listeners hear of each one.
 *   Order: the original goes island by island, so the two big functions (3.6 and 4.1 KB) push each other out of the 8 KB code
 *   cache for every single body. Here the motions of a run of islands without constraints come first, then the rest of each
 *   of them in the old order. Nothing in between reads another island: 0x5D46C0 writes its own motions, 0x5CABB0 reads the
 *   motion and writes the boxes of its own bodies. An island with constraints may touch a keyframed body of another island:
 *   it ends the run. With island listeners (world +0x15C) a run is one island.
 * 0x5DDC30 (bodies, n, world): new boxes of n bodies into the broadphase, then the pairs lost and made.
 * 0x5DF450 (dispatcher, bodies, n, input, filter, mode): puts the bodies in a hash map, then collides every contact entry whose other body
 *   is not in it. Bodies without an entry (most calls: a placed body in the air or at rest) leave nothing to do, so no map.
 * 0x636540 (simulation, step): the collision half: old contacts dropped, new step info, then 0x636AB0 for the bodies and
 *   0x6372C0 for the pairs of every island; both stop when the memory guard has fired.
 * 0x5838C0 (made, lost) drops pairs that are in both lists.
 * 0x583840 / 0x583770 (table, pairs, n, filter): the handler of the two types for each pair lost / made.
 * 0x592E30: a transform shape hands the ray with a collector on to its child; 0x592A40 the same for its box.
 * 0x5999E0 (box shape, matrix, out, margin): the box round a turned box.
 * The originals write their timers only into a monitor stream with room; the game has none (as in 0x636AB0). */
#include <stdint.h>

void *mips_resolve(uint32_t);
void mips_trap_insn(const char *, const char *);
uint32_t func_005B6DC0(void);
uint32_t func_005EA590(uint32_t);
uint32_t func_005DF060(uint32_t);
uint32_t func_005F3800(uint32_t);
uint32_t func_005D46C0(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_005CABB0(uint32_t, uint32_t, uint32_t);
uint32_t func_005C8470(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_005EABE0(uint32_t, uint32_t);
uint32_t func_005E34F0(uint32_t, uint32_t, uint32_t);
uint32_t func_005E3170(uint32_t, uint32_t);
uint32_t func_005838C0(uint32_t, uint32_t);
uint32_t func_00583840(uint32_t, uint32_t, uint32_t);
uint32_t func_00583770(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_00552AF0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_00636AB0(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_006372C0(uint32_t, uint32_t, uint32_t);
uint32_t func_005E36B0(uint32_t, uint32_t, uint32_t);
uint32_t func_005483E0(uint32_t, uint32_t, uint32_t);
uint32_t __real_func_005838C0(uint32_t, uint32_t);
#define A32(p) ((uint32_t)(uintptr_t)(p))
#define W(a) (*(volatile uint32_t *)(uintptr_t)(a))
#define F(a) (*(volatile float *)(uintptr_t)(a))
#define B(a) (*(volatile uint8_t *)(uintptr_t)(a))
#ifdef __sh__
#define KI_BUF
#else
#define KI_BUF static   /* 32-bit addresses in the host test */
#endif
#define KI_RUN 32
static inline __attribute__((always_inline)) void *ki_to(uint32_t a) {   /* as ic.h: a word >= 0x40000000 is the function itself */
    return __builtin_expect((int32_t)(a << 1 | a) < 0, 1) ? (void *)(uintptr_t)a : mips_resolve(a);
}
static inline __attribute__((always_inline)) void ki_mon(const char *f) {
    const uint32_t m = W(0x00872F68u);
    if (W(m + 4) < W(m + 0xC)) mips_trap_insn("mfc0", f);
}
static void ki_unlock(uint32_t w) {   /* the last one out makes the waiting changes */
    const uint32_t n = W(w + 0x84) - 1;
    W(w + 0x84) = n;
    if (!n && W(w + 0x80) && !B(w + 0x8C)) func_005F3800(w);
}

/* Boxes of keyframed bodies that stand still. The game keeps such bodies awake (sleep counter 255: spear traps, moving platforms at
 * rest), and 0x5CABB0 made the same box from the same words at every step. All it reads of a body without child boxes is kept
 * beside the box it made: shape and the shape's first sixteen words (radius, half sizes), transform, both centres, turning radius and angle, and the
 * input's tolerance and quantisation. All of it and the box itself the same: nothing to do. A body that moved, or a box somebody else
 * wrote or marked stale (max < min), is made again. Not looked at: vertices behind a shape's pointers, which the game does not change. */
#define KI_STILL 32   /* 192 bytes each; late 0x18 has 27 */
typedef uint32_t __attribute__((may_alias)) ki_w;
typedef struct { uint32_t shape[16], xf[16], c0[3], c1[3], turn[2], box[8]; } ki_still;
static ki_still ki_s[KI_STILL];
static uint32_t ki_key[KI_STILL], ki_in[13], ki_now;
static uint8_t ki_used[KI_STILL];
static int ki_same(const uint32_t *a, uint32_t b_, int n) {
    const ki_w *b = (const ki_w *)(uintptr_t)b_;
    do if (*a++ != *b++) return 0; while (--n);
    return 1;
}
static void ki_keep(uint32_t *a, uint32_t b_, int n) {
    const ki_w *b = (const ki_w *)(uintptr_t)b_;
    do *a++ = *b++; while (--n);
}
static void ki_box(uint32_t in, uint32_t list, uint32_t n) {
    const uint32_t b = W(list);
    if (n != 1 || B(b + 0xD8) != 6 || *(volatile uint16_t *)(uintptr_t)(b + 0x50)) { func_005CABB0(in, list, n); return; }
    if (ki_in[0] != W(in + 4) || !ki_same(ki_in + 1, in + 0x20, 12)) {
        ki_in[0] = W(in + 4); ki_keep(ki_in + 1, in + 0x20, 12);
        for (int i = 0; i < KI_STILL; i++) ki_key[i] = 0;
    }
    const uint32_t sh = W(b + 0x10);
    int k = 0, old = -1;
    for (; k < KI_STILL && ki_key[k] != b; k++)
        if (old < 0 && (!ki_key[k] || (uint8_t)(ki_now - ki_used[k]) > 1)) old = k;
    if (k < KI_STILL) {
        const ki_still *m = &ki_s[k];
        ki_used[k] = (uint8_t)ki_now;
        if (ki_same(m->c1, b + 0x130, 3) && ki_same(m->box, b + 0x30, 8) && ki_same(m->xf, b + 0xE0, 16) && ki_same(m->c0, b + 0x120, 3) &&
            ki_same(m->turn, b + 0x17C, 2) && ki_same(m->shape, sh, 16)) return;
    } else k = old;
    func_005CABB0(in, list, n);
    if (k < 0) return;   /* more of them than places: these are made every time */
    ki_still *m = &ki_s[k];
    ki_key[k] = b; ki_used[k] = (uint8_t)ki_now;
    ki_keep(m->shape, sh, 16); ki_keep(m->xf, b + 0xE0, 16); ki_keep(m->c0, b + 0x120, 3); ki_keep(m->c1, b + 0x130, 3);
    ki_keep(m->turn, b + 0x17C, 2); ki_keep(m->box, b + 0x30, 8);
}

uint32_t __wrap_func_005DE980(uint32_t sim, uint32_t step) {
    KI_BUF float in[28] __attribute__((aligned(16)));   /* 0x5C8470 writes up to +0x58; the original keeps 0x6C bytes */
    int32_t still[KI_RUN];
    const uint32_t w = W(sim + 8), info = w + 0x1A0;
    ki_mon("func_005DE980");
    ki_now++;
    for (uint32_t k = 0; k < 16; k += 4) W(w + 0x190 + k) = W(step + k);
    F(w + 0x2AC) = F(w + 0x2C0) * F(step + 8);
    F(w + 0x2B0) = (float)(int32_t)W(w + 0x2B4) * F(step + 12);
    for (uint32_t k = 0; k < 16; k += 4) F(w + 0x1B0 + k) = F(w + 0x2AC) * F(w + 0x10 + k);
    for (uint32_t k = 0; k < 16; k += 4) F(w + 0x1C0 + k) = F(step + 8) * F(w + 0x10 + k);
    func_005B6DC0();
    func_005EA590(w);
    W(w + 0x84) = W(w + 0x84) + 1;
    W(w + 0x88) = W(w + 0x88) - 1;
    func_005DF060(sim);
    W(w + 0x88) = W(w + 0x88) + 1;
    ki_unlock(w);
    W(w + 0x84) = W(w + 0x84) + 1;
    {   /* the turns of the sleep checks */
        const uint8_t t = (uint8_t)(B(info + 295) + 1);
        uint8_t f = B(info + 293);
        if (!((t + 4) & 7)) f ^= 1;
        if (!(t & 7)) f ^= 2;
        B(info + 293) = f;
        B(info + 295) = t & 15 ? t : 0;
        if (!(t & 15)) B(info + 294) = (uint8_t)(1 - B(info + 294));
    }
    {
        const float dt = F(w + 0x2AC), n = F(w + 0x2BC), i = F(w + 0x2B0), m = F(w + 0x2C0);
        in[0] = dt; in[1] = dt * n; in[2] = i; in[3] = F(step + 8); in[4] = F(step + 12);
        in[5] = m; in[6] = m * n; in[7] = F(w + 0x1F4) * i; in[8] = F(w + 0x1A8); in[9] = F(w + 0x1FC) * i;
        in[16] = F(w + 0x1A4); in[17] = F(w + 0x1A8);
    }
    for (int32_t i = (int32_t)W(w + 0x2C) - 1; i >= 0;) {
        const int32_t most = W(w + 0x15C) ? 1 : KI_RUN;
        int32_t n = 0;
        for (; n < most && n <= i; n++) {
            const uint32_t is = W(W(w + 0x28) + 4 * (uint32_t)(i - n));
            if (W(is + 12)) break;
            still[n] = (int32_t)func_005D46C0(info, w + 0x190, w + 0x1C0, W(is + 0x4C), W(is + 0x50), 0xD0);
        }
        const int32_t run = n ? n : 1;
        for (int32_t k = 0; k < run; k++, i--) {
            const uint32_t is = W(W(w + 0x28) + 4 * (uint32_t)i);
            int32_t s;
            if (n) {
                s = still[k];
                ki_box(W(W(is + 0x18) + 0x6C), W(is + 0x4C), W(is + 0x50));
            } else s = (int32_t)func_005C8470(w + 0x190, info, A32(in), is, W(is + 0x4C), W(is + 0x50));
            if (s >= 6 && (B(is + 0x28) & 0xC) && B(W(is + 0x18) + 0xC5)) func_005EABE0(W(is + 0x18), is);
            if (W(w + 0x15C)) func_005E34F0(w, is, step);
        }
    }
    ki_unlock(w);
    if (W(w + 0x144)) func_005E3170(w, step);
    return 0;
}

#define KI_ALLOC 0x00872F58u   /* the stack allocator: +0xC its top, +0x14 its start, +0x18 its end */
static __attribute__((noinline)) uint32_t ki_get(uint32_t size) {
    const uint32_t a = W(KI_ALLOC), p = W(a + 12), e = p + ((size + 16) & ~15u);
    if (W(a + 0x18) < e) return ((uint32_t (*)(uint32_t, uint32_t))ki_to(W(W(a) + 0x1C)))(a, (size + 16) & ~15u);
    W(a + 12) = e;
    return p;
}
static __attribute__((noinline)) void ki_put(uint32_t p) {
    const uint32_t a = W(KI_ALLOC);
    W(a + 12) = p;
    if (p == W(a + 0x14)) ((uint32_t (*)(uint32_t, uint32_t))ki_to(W(W(a) + 0x20)))(a, p);
}
typedef struct { uint32_t p, n, cap, own; } ki_pairs;
static void ki_drop(volatile ki_pairs *l) {
    ki_put(l->own);
    if (!(l->cap & 0x80000000u)) func_00552AF0(W(KI_ALLOC), l->p, (l->cap & 0x3FFFFFFFu) << 3, 22);
}
uint32_t __wrap_func_005DDC30(uint32_t bodies, uint32_t n, uint32_t w) {
    KI_BUF volatile ki_pairs l[2];   /* made, lost */
    KI_BUF uint32_t one;
    KI_BUF volatile uint8_t ok;
    ki_mon("func_005DDC30");
    for (int k = 0; k < 2; k++) {
        const uint32_t m = W(w + 0x2FC);
        l[k].n = 0;
        l[k].p = l[k].own = ki_get(m << 3);
        l[k].cap = m | 0x80000000u;
    }
    const uint32_t box = ki_get(n << 5), ids = ki_get(n << 2);
    for (uint32_t i = 0, d = box; (int32_t)i < (int32_t)n; i++, d += 32) {
        const uint32_t e = W(bodies + 4 * i);
        W(ids + 4 * i) = e + 0x24;
        if (W(e + 0x40) < W(e + 0x30)) { one = e; func_005CABB0(W(w + 0x6C), A32(&one), 1); }   /* no box yet */
        for (uint32_t k = 0; k < 32; k += 4) W(d + k) = W(e + 0x30 + k);
    }
    const uint32_t bp = W(w + 0x54);
    ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))ki_to(W(W(bp) + 0x34)))(bp, ids, box, n, A32(&l[0]), A32(&l[1]));
    ki_put(ids);
    ki_put(box);
    if ((int32_t)(l[0].n + l[1].n) > 0) {
        func_005838C0(A32(&l[0]), A32(&l[1]));
        func_00583840(W(w + 0x58), l[1].p, l[1].n);
        const uint32_t mem = W(0x00872F64u);
        ((uint32_t (*)(uint32_t, uint32_t, uint32_t))ki_to(W(W(mem) + 0x68)))(A32(&ok), mem, 640u * l[0].n);
        if (ok) {
            const uint32_t f = W(w + 0x70);
            func_00583770(W(w + 0x58), l[0].p, l[0].n, f ? f + 8 : 0);
        } else W(W(0x00872F64u) + 4) = 1;
    }
    ki_drop(&l[1]);
    ki_drop(&l[0]);
    return 0;
}

uint32_t __real_func_005DF450(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t __wrap_func_005DF450(uint32_t d, uint32_t bodies, uint32_t n, uint32_t in, uint32_t filter, uint32_t mode) {
    for (uint32_t i = 0; (int32_t)i < (int32_t)n; i++)
        if ((int32_t)W(W(bodies + 4 * i) + 0x60) > 0) return __real_func_005DF450(d, bodies, n, in, filter, mode);
    return 0;
}

#define KI_FULL() (W(W(0x00872F64u) + 4) == 1)
uint32_t __wrap_func_00636540(uint32_t sim, uint32_t step) {
    ki_mon("func_00636540");
    if (B(sim + 36)) {
        for (int32_t i = (int32_t)W(sim + 52) - 1; i >= 0; i--) {
            const uint32_t e = W(sim + 48) + 112 * (uint32_t)i, a = W(e + 4), b = W(e + 8), o = W(e + 16);
            ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))ki_to(W(W(o) + 40)))(o, a + 16, b + 16, W((B(a + 216) == 7 ? b : a) + 184), e + 64);
        }
        W(sim + 52) = 0;
    }
    const uint32_t w = W(sim + 8);
    for (uint32_t k = 0; k < 16; k += 4) W(w + 0x190 + k) = W(step + k);
    for (uint32_t k = 0, d = W(w + 0x6C) + 0x50; k < 16; k += 4) W(d + k) = W(step + k);
    F(w + 0x2AC) = F(w + 0x2C0) * F(step + 8);
    F(w + 0x2B0) = (float)(int32_t)W(w + 0x2B4) * F(step + 12);
    W(w + 0x84) = W(w + 0x84) + 1;
    for (int32_t i = 0; i < (int32_t)W(w + 0x2C); i++) {
        const uint32_t is = W(W(w + 0x28) + 4 * (uint32_t)i);
        func_00636AB0(sim, W(is + 0x4C), W(is + 0x50), w, 0);
        if (KI_FULL()) { ki_unlock(w); return 0; }
    }
    ki_unlock(w);
    W(w + 0x84) = W(w + 0x84) + 1;
    for (int32_t i = 0; i < (int32_t)W(w + 0x2C); i++) {
        const uint32_t is = W(W(w + 0x28) + 4 * (uint32_t)i);
        func_006372C0(sim, is, W(w + 0x6C));
        if (KI_FULL()) break;
        if (W(w + 0x168)) func_005E36B0(w, is, step);
    }
    ki_unlock(w);
    return 0;
}

/* The original compares every lost pair with every made one while one list has less than 32 (Lancer 0x28: about 154 x 170 an update, 4.3 ms); with 32
 * and more in both it has its hash table.  Here the shorter list goes into a small table and the longer one is read once.  A pair takes the first equal one that is
 * left, so in lists with equal pairs the same ones stay, in the same order; what lies behind the new ends is not the original's. */
static inline __attribute__((always_inline)) uint32_t ki_pkey(uint32_t x, uint32_t y) { const uint32_t h = x + y; return (h >> 4 ^ h >> 10) & 63; }   /* the same for (y, x) */
uint32_t __wrap_func_005838C0(uint32_t made, uint32_t lost) {
    const uint32_t nl = W(lost + 4), nm = W(made + 4), swap = nl > nm, ns = swap ? nm : nl, nb = swap ? nl : nm;
    uint32_t keep = nl;
    if ((int32_t)ns >= 32) return __real_func_005838C0(made, lost);
    if ((int32_t)ns > 0) {
        uint32_t *const s = (uint32_t *)(uintptr_t)W(swap ? made : lost), *const b = (uint32_t *)(uintptr_t)W(swap ? lost : made);
        uint32_t head[16], left = 0xFFFFFFFFu >> (32 - ns), k = 0;
        uint8_t next[32], *const at = (uint8_t *)head;
        for (uint32_t i = 0; i < 16; i++) head[i] = 0xFFFFFFFFu;
        for (uint32_t i = ns; i-- > 0;) { const uint32_t h = ki_pkey(s[2 * i], s[2 * i + 1]); next[i] = at[h]; at[h] = (uint8_t)i; }
        for (uint32_t i = 0; i < nb; i++) {
            const uint32_t x = b[2 * i], y = b[2 * i + 1];
            uint32_t c = at[ki_pkey(x, y)];
            for (; c != 255; c = next[c]) {
                const uint32_t p = s[2 * c], q = s[2 * c + 1];
                if (((p == x && q == y) || (q == x && p == y)) && left >> c & 1) break;
            }
            if (__builtin_expect(c != 255, 0)) { left &= ~(1u << c); continue; }
            if (k != i) { b[2 * k] = x; b[2 * k + 1] = y; }
            k++;
        }
        uint32_t n = 0;
        if (k != nb) for (uint32_t i = 0; i < ns; i++) if (left >> i & 1) { if (n != i) { s[2 * n] = s[2 * i]; s[2 * n + 1] = s[2 * i + 1]; } n++; }
        if (k == nb) n = ns;
        W(made + 4) = swap ? n : k;
        keep = swap ? k : n;
    }
    const uint32_t cap = W(lost + 8) & 0x3FFFFFFFu;
    if ((int32_t)cap < (int32_t)keep) func_005483E0(lost, keep < 2 * cap ? 2 * cap : keep, 8);
    W(lost + 4) = keep;
    return 0;
}
typedef uint32_t (*ki_call2)(uint32_t, uint32_t);
static inline __attribute__((always_inline)) void ki_pair(uint32_t table, uint32_t p, uint32_t slot) {
    const uint32_t o = W(table + 32u * (uint32_t)(int32_t)(int8_t)B(W(p) + 4) + 4u * (uint32_t)(int32_t)(int8_t)B(W(p + 4) + 4));
    ((ki_call2)ki_to(W(W(o) + slot)))(o, p);
}
uint32_t __wrap_func_00583840(uint32_t table, uint32_t p, uint32_t n) {
    for (int32_t i = (int32_t)n; --i >= 0; p += 8) ki_pair(table, p, 16);
    return 0;
}
uint32_t __wrap_func_00583770(uint32_t table, uint32_t p, uint32_t n, uint32_t filter) {
    KI_BUF volatile uint8_t ok;
    for (int32_t i = (int32_t)n; --i >= 0; p += 8) {
        const uint32_t a = W(p), b = W(p + 4);
        ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t))ki_to(W(W(filter) + 12)))(A32(&ok), filter, a + (uint32_t)(int32_t)(int8_t)B(a + 5), b + (uint32_t)(int32_t)(int8_t)B(b + 5));
        if (ok) ki_pair(table, p, 12);
    }
    return 0;
}
typedef uint32_t (*ki_call4)(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t __wrap_func_00592E30(uint32_t s, uint32_t a, uint32_t b, uint32_t c) { s = W(s + 52); return ((ki_call4)ki_to(W(W(s) + 28)))(s, a, b, c); }
void __wrap_func_00592A40(uint32_t s, uint32_t m, uint32_t out, float margin) {
    s = W(s + 52);
    ((void (*)(uint32_t, uint32_t, uint32_t, float))ki_to(W(W(s) + 36)))(s, m, out, margin);
}
void __wrap_func_005999E0(uint32_t s_, uint32_t m_, uint32_t out_, float margin) {
    const float *s = (const float *)(uintptr_t)s_, *m = (const float *)(uintptr_t)m_;
    float *out = (float *)(uintptr_t)out_;
    const float r = margin + s[4], x = s[8], y = s[9], z = s[10], cx = s[12], cy = s[13], cz = s[14];
    for (int k = 0; k < 4; k++, m++, out++) {
        const float a = m[0], b = m[4], c = m[8];
        const float e = __builtin_fabsf(x * a) + __builtin_fabsf(y * b) + (__builtin_fabsf(z * c) + r);
        const float p = k == 3 ? 0.0f : m[12] + (cx * a + cy * b + cz * c);
        out[4] = e + p;
        out[0] = -e + p;
    }
}
