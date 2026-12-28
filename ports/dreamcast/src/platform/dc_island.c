/* Drivers of the physics step (ld --wrap, Makefile GAME_WRAPS), exact natives; host test tests/asm_c/test_cast.sh.
 * 0x5DE980 (simulation, step): step info of the world, then every active island: motions (0x5D46C0) and boxes (0x5CABB0), or
 *   the solver (0x5C8470) when it has constraints; quiet islands may go to sleep, listeners hear of each one.
 *   Order: the original goes island by island, so the two big functions (3.6 and 4.1 KB) push each other out of the 8 KB code
 *   cache for every single body. Here the motions of a run of islands without constraints come first, then the rest of each
 *   of them in the old order. Nothing in between reads another island: 0x5D46C0 writes its own motions, 0x5CABB0 reads the
 *   motion and writes the boxes of its own bodies. An island with constraints may touch a keyframed body of another island:
 *   it ends the run. With island listeners (world +0x15C) a run is one island.
 * 0x5DDC30 (bodies, n, world): new boxes of n bodies into the broadphase, then the pairs lost and made.
 * 0x5D1490 (body): a body at another place; see there.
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

/* Keyframed bodies that stand still. The game keeps them awake (platforms, traps, gates: 221 of the 225 bodies of an Eggmanland day), and each step moved them by
 * nothing (0x5D46C0), made the same box from the same words (0x5CABB0) and put it where it was in the broadphase (0x636AB0).
 * A body of type 6 without velocity and child boxes: a sum (two words) over all that the two functions read or write of it is taken before and after its step:
 * the motion's matrix .. angular velocity, but the time in the fourth word of the old centre, the box, the shape and the shape's first sixteen words. Equal: the step
 * is one that changes nothing, and as long as the sum stays the same only that time is written and the counts for falling asleep go on (hk_motion_rest).
 * Whoever moves the body, gives it a velocity, a shape or a box, or marks its box stale changes the sum. Not looked at: vertices behind a shape's pointers,
 * which the game does not change. One word changed always shows in the sum's first half. The input's tolerance and quantisation, and the
 * step's 1 / dt (a word of the results), are the same for all bodies: ki_in; another one makes all anew. */
#define KI_STILL 256   /* by the island's number: a list that loses one moves only its last */
typedef uint32_t __attribute__((may_alias)) ki_w;
typedef struct { uint32_t a, b; } ki_sum;
static struct { uint32_t body; ki_sum s; } ki_s[KI_STILL];
static uint32_t ki_in[14];
int32_t hk_motion_rest(uint32_t, uint32_t, int32_t);
static __attribute__((noinline, optimize("O2"))) ki_sum ki_add(ki_sum s, uint32_t p_, int n8) {
    const ki_w *p = (const ki_w *)(uintptr_t)p_;
    uint32_t a = s.a, b = s.b;
#define KI_1 a = (a << 1 | a >> 31) ^ *p++; b += a;
    do { __builtin_prefetch(p + 8); KI_1 KI_1 KI_1 KI_1 KI_1 KI_1 KI_1 KI_1 } while (--n8);
#undef KI_1
    s.a = a; s.b = b;
    return s;
}
static ki_sum ki_of(uint32_t b) {
    const uint32_t t = W(b + 0x12C), sh = W(b + 0x10);
    ki_sum s = { b, sh };
    W(b + 0x12C) = 0;
    s = ki_add(s, b + 0xE0, 7);
    W(b + 0x12C) = t;
    return ki_add(ki_add(s, b + 0x30, 1), sh, 2);
}
/* the island's body when it is one, of this world, and may stand still; else 0 */
static uint32_t ki_quiet(uint32_t w, uint32_t is) {
    if (W(is + 0x50) != 1 || W(is + 0x18) != w) return 0;
    const uint32_t b = W(W(is + 0x4C));
    if (B(b + 0xD8) != 6 || *(volatile uint16_t *)(uintptr_t)(b + 0x50)) return 0;
    return (W(b + 0x1A0) | W(b + 0x1A4) | W(b + 0x1A8) | W(b + 0x1AC) | W(b + 0x1B0) | W(b + 0x1B4) | W(b + 0x1B8) | W(b + 0x1BC)) << 1 ? 0 : b;
}
static void ki_input(uint32_t w) {
    const uint32_t in = W(w + 0x6C);
    uint32_t d = 0;
    for (int i = 0; i < 14; i++) {
        const uint32_t v = i == 0 ? W(in + 4) : i == 13 ? W(w + 0x19C) : W(in + 0x1C + 4 * (uint32_t)i);
        d |= v ^ ki_in[i]; ki_in[i] = v;
    }
    if (d) for (int i = 0; i < KI_STILL; i++) ki_s[i].body = 0;
}
/* 0x60A860's broadphase, and no end point of the body's box passes another one: the update (0x636AB0) makes and ends no pair, it only writes
 * the keys (or writes what is there). The condition of an axis is that of sap_move (dc_gamefast.c); all three must hold before one key is written.
 * Noted moves of the player are looked at first as there (dc_px_moved, dc_px_tie); when they are made now, the lists are looked at again */
extern uint32_t dc_px_on, dc_sw_key;
void dc_px_moved(uint32_t sap, uint32_t ids, uint32_t n);
void dc_px_tie(uint32_t sap, const uint32_t *nk);
#define H(a) (*(volatile uint16_t *)(uintptr_t)(a))
static int ki_placed(uint32_t w, uint32_t b) {
    const uint32_t bp = W(w + 0x54);
    if (W(bp) != 0x00861130u || W(bp + 0x10)) return 0;
    uint32_t nk[6], at[6];
    const uint32_t sh = B(b + 0x3F) & 31u;
    for (uint32_t k = 0; k < 3; k++) {
        const uint32_t lo = W(b + 0x30 + 4 * k), hi = W(b + 0x40 + 4 * k);
        if (!k && hi < lo) return 0;                                      /* no box yet */
        nk[k] = (lo - ((uint32_t)B(b + 0x3C + k) << sh)) >> 15 & 0xFFFEu;
        nk[3 + k] = (hi + ((uint32_t)B(b + 0x4C + k) << sh)) >> 15 | 1u;
    }
    for (;;) {
        uint32_t h = W(bp + 0xA0) + (W(b + 0x24) << 4) + 8, L = bp + 0xAC, new = 0;
        for (uint32_t k = 0; k < 3; k++, L += 12) {
            const uint32_t l = W(L), p = l + 4 * (uint32_t)H(h), e = l + 4 * (uint32_t)H(h + (k ? 4 : 2)), lo = nk[k], hi = nk[3 + k];
            if (e <= p) return 0;
            const uint32_t d = (H(p) ^ lo) | (H(e) ^ hi);
            if (d && !(lo >= H(p - 4) && H(e + 4) >= hi && (e - 4 == p ? lo <= hi : hi >= H(e - 4) && H(p + 4) >= lo))) return 0;
            new |= d; at[k] = p; at[3 + k] = e;
            h -= k ? -2 : 8;
        }
        if (dc_px_on) {
            KI_BUF uint32_t id; id = b + 0x24;
            dc_px_moved(bp, A32(&id), 1);
            if (dc_px_on) dc_px_tie(bp, nk);
            if (!dc_px_on) continue;
        }
        if (new) { dc_sw_key = 0; for (uint32_t k = 0; k < 6; k++) H(at[k]) = (uint16_t)nk[k]; }
        return 1;
    }
}

static uint32_t ki_left_n;
static void ki_left_look(uint32_t w);   /* see 0x5D1490 */
uint32_t __wrap_func_005DE980(uint32_t sim, uint32_t step) {
    KI_BUF float in[28] __attribute__((aligned(16)));   /* 0x5C8470 writes up to +0x58; the original keeps 0x6C bytes */
    int32_t still[KI_RUN];
    ki_sum was[KI_RUN];
    uint8_t how[KI_RUN];   /* 0: moves, 1: stands still, 2: its first step without velocity, or the last one still changed it */
    const uint32_t w = W(sim + 8), info = w + 0x1A0;
    ki_mon("func_005DE980");
    if (ki_left_n) ki_left_look(w);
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
    ki_input(w);
    for (int32_t i = (int32_t)W(w + 0x2C) - 1; i >= 0;) {
        const int32_t most = W(w + 0x15C) ? 1 : KI_RUN;
        int32_t n = 0;
        for (; n < most && n <= i; n++) {
            const uint32_t is = W(W(w + 0x28) + 4 * (uint32_t)(i - n));
            if (W(is + 12)) break;
            const uint32_t b = ki_quiet(w, is);
            how[n] = 0;
            if (b) {
                const uint32_t m = (uint32_t)(i - n) % KI_STILL;
                how[n] = 2; was[n] = ki_of(b);
                if (ki_s[m].body == b && ki_s[m].s.a == was[n].a && ki_s[m].s.b == was[n].b) {
                    how[n] = 1; W(b + 0x12C) = W(w + 0x190);
                    still[n] = hk_motion_rest(info, b + 0xD0, 0x7FFFFFFF);
                    continue;
                }
            }
            still[n] = (int32_t)func_005D46C0(info, w + 0x190, w + 0x1C0, W(is + 0x4C), W(is + 0x50), 0xD0);
        }
        const int32_t run = n ? n : 1;
        for (int32_t k = 0; k < run; k++, i--) {
            const uint32_t is = W(W(w + 0x28) + 4 * (uint32_t)i);
            int32_t s;
            if (n) {
                s = still[k];
                if (how[k] != 1) func_005CABB0(W(W(is + 0x18) + 0x6C), W(is + 0x4C), W(is + 0x50));
                if (how[k] == 2) {
                    const uint32_t b = W(W(is + 0x4C)), m = (uint32_t)i % KI_STILL;
                    const ki_sum t = ki_of(b);
                    ki_s[m].body = t.a == was[k].a && t.b == was[k].b ? b : 0; ki_s[m].s = t;
                }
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
extern uint32_t dc_sap_w;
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
    dc_sap_w = w;   /* pairs that come to nothing are left out (dc_gamefast.c sap_sift) */
    ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))ki_to(W(W(bp) + 0x34)))(bp, ids, box, n, A32(&l[0]), A32(&l[1]));
    dc_sap_w = 0;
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
/* Its hash map { table, count (bit 31: the table is not the map's own), mask } made and dropped: the original takes 128 bytes from the
 * pool, fills them, asks for room for n bodies, takes a second table (32 bytes for the one body of most calls), fills that, moves the
 * entries, gives the first back, and the second at the end. Here the table of up to five bodies lies on the stack from the start, as
 * large as the original's second one: the same places in it. */
static uint32_t ki_map_at, ki_map_mask;
uint32_t __real_func_00549030(uint32_t), __real_func_005489D0(uint32_t, uint32_t);
uint32_t __wrap_func_00549030(uint32_t m) {
    const uint32_t t = ki_map_at;
    if (!t) return __real_func_00549030(m);
    ki_map_at = 0;   /* a map made further down is another one */
    W(m) = t;
    W(m + 4) = 0x80000000u;
    W(m + 8) = ki_map_mask;
    for (uint32_t i = 0; i <= ki_map_mask; i++) W(t + 4 * i) = 0xFFFFFFFFu;   /* the keys; a value is read behind its key only */
    return m;
}
uint32_t __wrap_func_005489D0(uint32_t m, uint32_t n) {
    return W(m + 4) == 0x80000000u ? 0 : __real_func_005489D0(m, n);   /* has its room already */
}
static __attribute__((noinline)) uint32_t ki_mapped(uint32_t d, uint32_t bodies, uint32_t n, uint32_t in, uint32_t filter, uint32_t mode) {
    KI_BUF uint32_t t[32];
    ki_map_at = n > 5 ? 0 : A32(t);
    ki_map_mask = n < 2 ? 3 : n < 3 ? 7 : 15;
    __real_func_005DF450(d, bodies, n, in, filter, mode);
    ki_map_at = 0;
    return 0;
}
uint32_t __wrap_func_005DF450(uint32_t d, uint32_t bodies, uint32_t n, uint32_t in, uint32_t filter, uint32_t mode) {
    for (uint32_t i = 0; (int32_t)i < (int32_t)n; i++)
        if ((int32_t)W(W(bodies + 4 * i) + 0x60) > 0) return ki_mapped(d, bodies, n, in, filter, mode);
    return 0;
}

/* 0x5D1490 (body): the body was given another place: its contact entries looked at anew (0x636310 -> 0x5DF3D0 -> 0x5DF450), its box marked stale, contacts
 * that wait dropped (0x637C50), then its new box into the broadphase and the island woken. 82 calls an update in Lancer (0x28), seven small functions each, most
 * with nothing to do. In a locked world the original queues it.
 * Switched off: a fixed body (motion type 7) without contact entries in layer 1, the layer that the filter lets meet nothing (func_001EF830: pairs, rays and casts alike).
 * Where it stands in the broadphase cannot be seen, so there it is placed once and then left, its box marked stale. Lancer keeps 64 such shots at its own place and
 * moves them with itself, each through the boxes of the others. Such bodies are listed (ki_left). func_001FBF60 / func_001EFD40, which change a body's layer, ask
 * dc_body_place first (dc_proxy.c), and every step looks through the list (ki_left_look): one that is no longer switched off is placed there at the latest. A body in the
 * list is only read once the broadphase's own table of handles says that it is there. Test: tests/asm_c/test_sift.sh. */
#ifdef __sh__
uint32_t func_00636310(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t func_001F32E0(uint32_t, uint32_t, uint32_t, uint32_t);
#define KI_636310(a) ((a) == 0x00636310u || (a) == A32(func_00636310))
#define KI_1F32E0(a) ((a) == 0x001F32E0u || (a) == A32(func_001F32E0))
#else
#define KI_636310(a) ((a) == 0x00636310u)
#define KI_1F32E0(a) ((a) == 0x001F32E0u)
#endif
uint32_t __real_func_005D1490(uint32_t);
uint32_t func_005DF450(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t), func_00637C50(uint32_t, uint32_t), func_005DDC30(uint32_t, uint32_t, uint32_t);
uint32_t func_005CF460(uint32_t), func_005E3A30(uint32_t, uint32_t);
static inline __attribute__((always_inline)) int ki_off(uint32_t w, uint32_t b) {
    const uint32_t f = W(w + 0x70);
    return W(b + 0x2C) == 1 && B(b + 0xD8) == 7 && B(b + 0x28) == 1 && (int32_t)W(b + 0x60) <= 0 && f && KI_1F32E0(W(W(f + 8) + 0xC));
}
#define KI_LEFT 128u
#define KI_MARK 0x4F460000u   /* + its number, in the second word of the stale box: the body is ki_left[number] */
static struct { uint32_t b, id; } ki_left[KI_LEFT];
static uint32_t ki_left_n;   /* the numbers in use lie below it */
uint32_t dc_left_late;       /* bodies that ki_left_look had to place: another way to change a layer (0 so far) */
#define KI_STALE(b) (W((b) + 0x40) < W((b) + 0x30))
static inline __attribute__((always_inline)) int ki_is_left(uint32_t b) {
    const uint32_t m = W(b + 0x34) ^ KI_MARK;
    return KI_STALE(b) && m < KI_LEFT && ki_left[m].b == b;
}
static __attribute__((noinline)) void ki_leave(uint32_t b) {   /* placed just now: from here on it stays */
    uint32_t i = 0;
    while (i < ki_left_n && ki_left[i].b && ki_left[i].b != b) i++;
    if (i == KI_LEFT) return;
    if (i == ki_left_n) ki_left_n++;
    ki_left[i].b = b;
    ki_left[i].id = W(b + 0x24);
    W(b + 0x30) = 1;
    W(b + 0x34) = KI_MARK + i;
    W(b + 0x40) = 0;
}
static __attribute__((noinline)) void ki_left_look(uint32_t w) {
    const uint32_t bp = W(w + 0x54), hb = W(bp + 0xA0), nh = W(bp + 0xA4);
    uint32_t top = 0;
    for (uint32_t i = 0; i < ki_left_n; i++) {
        const uint32_t b = ki_left[i].b;
        uint32_t id = ki_left[i].id;
        if (!b) continue;
        if (id >= nh || W(hb + 16 * id + 12) != b + 0x24) {   /* another number, or gone */
            for (id = 0; id < nh && W(hb + 16 * id + 12) != b + 0x24; id++) ;
            if (id == nh) { ki_left[i].b = 0; continue; }
            ki_left[i].id = id;
        }
        if (W(b + 0x2C) == 1 && B(b + 0xD8) == 7 && KI_STALE(b) && W(b + 0x34) == KI_MARK + i) { top = i + 1; continue; }
        ki_left[i].b = 0;
        if (KI_STALE(b) && W(b + 0x34) == KI_MARK + i) { dc_left_late++; __real_func_005D1490(b); }
    }
    ki_left_n = top;
}
/* the layer of body b is about to change */
void dc_body_place(uint32_t b) {
    if (b && W(b + 8) && KI_STALE(b) && (W(b + 0x34) ^ KI_MARK) < KI_LEFT) __real_func_005D1490(b);   /* the list drops it by itself */
}
uint32_t __wrap_func_005D1490(uint32_t b) {
    KI_BUF uint32_t one;
    const uint32_t w = W(b + 8);
    if (!w) return 0;
    if (W(w + 0x84)) return __real_func_005D1490(b);
    W(w + 0x84) = 1;
    one = b;
    const uint32_t sim = W(w + 8), v = W(W(sim) + 0x28);
    const int off = ki_off(w, b), left = off && ki_is_left(b);
    if (KI_636310(v)) {
        if ((int32_t)W(b + 0x60) > 0) func_005DF450(sim, A32(&one), 1, W(w + 0x6C), 0x00777338u, 0);
        W(b + 0x30) = 1;
        W(b + 0x40) = 0;
        if ((int32_t)W(sim + 0x34) > 0) func_00637C50(sim, b);
    } else ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))ki_to(v))(sim, A32(&one), 1, w, 0);
    if (W(b + 0x10) && !left) {
        func_005DDC30(A32(&one), 1, w);
        if (off) ki_leave(b);
    }
    const uint32_t is = W(b + 0xB8);
    if (!is || !(B(is + 0x28) & 12)) {
        if (B(w + 0xC6) && B(b + 0xD8) != 7) func_005CF460(b);
        if ((int32_t)W(w + 0x138) > 0) func_005E3A30(w, b);
    }
    ki_unlock(w);
    return 0;
}

/* 0x1FBDD0 (object, matrix of the game): its body gets that pose (0x1F1450, 0x5D1680).  Lancer and Raybird send each of their 64 stored shots to their own place every
 * update (0x490450), always unturned, and nothing reads where a body in ki_left stands (73 of 82 calls an update).  For such a body with the unit rotation the call comes
 * down to the words below: the motion's (0x54EDA0 with the unit matrix: quaternion 0 0 0 1), the stale box, and the world's listeners.  Any other case, and every body that is
 * not in the list any more, goes the whole way.  Test: tests/asm_c/test_shot.sh. */
uint32_t func_005D7AD0(uint32_t, uint32_t);
void __real_func_001FBDD0(uint32_t, uint32_t);
#ifdef __sh__
#define KI_5D7AD0(a) ((a) == 0x005D7AD0u || (a) == A32(func_005D7AD0))
#else
#define KI_5D7AD0(a) ((a) == 0x005D7AD0u)
#endif
__attribute__((optimize("fp-contract=off")))
void __wrap_func_001FBDD0(uint32_t t, uint32_t m) {
    const uint32_t b = W(t + 0x20), w = b ? W(b + 8) : 0, one = 0x3F800000u;
    if (!w || W(t + 0x28) || !ki_is_left(b) || !ki_off(w, b) || (W(w + 0x84) | W(w + 0x88) | W(w + 0x80))
        || ((W(m) ^ one) | (W(m + 20) ^ one) | (W(m + 40) ^ one) | W(m + 4) | W(m + 8) | W(m + 16) | W(m + 24) | W(m + 32) | W(m + 36))) goto whole;
    const uint32_t sim = W(w + 8);
    if (!KI_636310(W(W(sim) + 0x28)) || (int32_t)W(sim + 0x34) > 0 || !KI_5D7AD0(W(W(b + 0xD0) + 0x44))) goto whole;
    {   const uint32_t s = b + 0xE0;
        const float x = F(s + 128), y = F(s + 132), z = F(s + 136), px = F(m + 48), py = F(m + 52), pz = F(m + 56);
        const float cx = px + ((x * 1.0f + y * 0.0f) + z * 0.0f), cy = py + ((x * 0.0f + y * 1.0f) + z * 0.0f), cz = pz + ((x * 0.0f + y * 0.0f) + z * 1.0f);
        W(b + 0x30) = 1; W(b + 0x40) = 0;
        W(s) = one; W(s + 4) = 0; W(s + 8) = 0; W(s + 12) = 0;
        W(s + 16) = 0; W(s + 20) = one; W(s + 24) = 0; W(s + 28) = 0;
        W(s + 32) = 0; W(s + 36) = 0; W(s + 40) = one; W(s + 44) = 0;
        W(s + 48) = W(m + 48); W(s + 52) = W(m + 52); W(s + 56) = W(m + 56); W(s + 60) = one;
        F(s + 64) = cx; F(s + 68) = cy; F(s + 72) = cz;                                  /* (the time in +0x12C stays) */
        F(s + 80) = cx; F(s + 84) = cy; F(s + 88) = cz; W(s + 92) = 0;
        W(s + 96) = 0; W(s + 100) = 0; W(s + 104) = 0; W(s + 108) = one;
        W(s + 112) = 0; W(s + 116) = 0; W(s + 120) = 0; W(s + 124) = one;
        W(s + 144) = 0; W(s + 148) = 0; W(s + 152) = 0; W(s + 156) = 0;
    }
    const uint32_t is = W(b + 0xB8);
    if ((int32_t)W(w + 0x138) > 0 && (!is || !(B(is + 0x28) & 12))) {
        W(w + 0x84) = 1;
        func_005E3A30(w, b);
        ki_unlock(w);
    }
    return;
whole:
    __real_func_001FBDD0(t, m);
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
        const uint32_t l = W(is + 0x4C), n = W(is + 0x50);
        if (n != 1 || !ki_placed(w, W(l))) func_00636AB0(sim, l, n, w, 0);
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

/* The original compares every lost pair with every made one while one list has less than 32 (Lancer 0x28: about 154 x 170 an update, 4.3 ms).  Here the shorter
 * list goes into a small table and the longer one is read once.  A pair takes the first equal one that is left, so in lists with equal pairs the same ones stay, in
 * the same order; what lies behind the new ends is not the original's. */
static inline __attribute__((always_inline)) uint32_t ki_pkey(uint32_t x, uint32_t y) { const uint32_t h = x + y; return (h >> 4 ^ h >> 10) & 63; }   /* the same for (y, x) */
/* 32 and more in both lists: another rule (the original's hash table, 0x5495C0 / 0x5496A0 / 0x549380).  Of equal made pairs the first stays with their number; a lost
 * pair takes one from it and goes, and with the last one the made pair goes too.  The number: index of the first << 8 | how many, as there; 0 = used up.
 * A made pair with 0 as its first body is dropped, as there. */
static __attribute__((noinline)) void ki_many(const uint32_t made, const uint32_t lost, const uint32_t nm, const uint32_t nl) {
    uint32_t m = 64;
    while (m < nm && m < 1024) m *= 2;
    uint32_t *const num = (uint32_t *)(uintptr_t)ki_get(6 * nm + 2 * m);
    uint16_t *const next = (uint16_t *)(num + nm), *const at = next + nm;
    uint32_t *const a = (uint32_t *)(uintptr_t)W(made), *const b = (uint32_t *)(uintptr_t)W(lost);
    for (uint32_t i = 0; i < m; i++) at[i] = 0xFFFF;
    for (uint32_t i = 0; i < nm; i++) {
        const uint32_t x = a[2 * i], y = a[2 * i + 1], h = x + y;
        uint16_t *const l = &at[(h >> 4 ^ h >> 10) & (m - 1)];
        uint32_t c = *l;
        for (; c != 0xFFFF; c = next[c]) if (a[2 * c] + a[2 * c + 1] == h && (a[2 * c] == x || a[2 * c] == y)) break;
        if (c != 0xFFFF) { num[c]++; a[2 * i] = 0; continue; }
        num[i] = i << 8 | 1; next[i] = *l; *l = (uint16_t)i;
    }
    uint32_t keep = 0;
    for (uint32_t i = 0; i < nl; i++) {
        const uint32_t x = b[2 * i], y = b[2 * i + 1], h = x + y;
        uint32_t c = at[(h >> 4 ^ h >> 10) & (m - 1)];
        for (; c != 0xFFFF; c = next[c]) if (num[c] && a[2 * c] + a[2 * c + 1] == h && (a[2 * c] == x || a[2 * c] == y)) break;
        if (c != 0xFFFF) {
            const uint32_t v = num[c];
            if ((v & 0xFF) < 2) { num[c] = 0; a[2 * (v >> 8)] = 0; } else num[c] = v - 1;
            continue;
        }
        b[2 * keep] = x; b[2 * keep + 1] = y; keep++;
    }
    const uint32_t cl = W(lost + 8) & 0x3FFFFFFFu, cm = W(made + 8) & 0x3FFFFFFFu;
    if ((int32_t)cl < (int32_t)keep) func_005483E0(lost, keep < 2 * cl ? 2 * cl : keep, 8);
    W(lost + 4) = keep;
    uint32_t k = 0;
    for (uint32_t i = 0; i < nm; i++) { const uint32_t x = a[2 * i], y = a[2 * i + 1]; if (x) { a[2 * k] = x; a[2 * k + 1] = y; k++; } }
    if ((int32_t)cm < (int32_t)k) func_005483E0(made, k < 2 * cm ? 2 * cm : k, 8);
    ki_put((uint32_t)(uintptr_t)num);
    W(made + 4) = k;
}
uint32_t __wrap_func_005838C0(uint32_t made, uint32_t lost) {
    const uint32_t nl = W(lost + 4), nm = W(made + 4), swap = nl > nm, ns = swap ? nm : nl, nb = swap ? nl : nm;
    uint32_t keep = nl;
    if ((int32_t)ns >= 32) { ki_many(made, lost, nm, nl); return 0; }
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

/* ---- convex hull of eight points (0x6461B0, hkGeometryUtility) ----
 * A change of Sonic's parameters (0x1D7330: a boost begins or ends) builds his three attack volumes again, each the hull of eight corners made from four
 * parameters, 2-3 ms apiece and always the same few.  The result depends on the points alone (test_hull.sh; but for the corners' fourth word, which the original leaves as it finds it), so the last ones are kept: the three arrays word by
 * word, in blocks as large as the original's.  More points, or a hull with more faces than these: the original each time. */
enum { HU_N = 4, HU_PT = 8, HU_F = 12 };
static struct { uint32_t key[3 * HU_PT], n[3], cap[3], v[4 * HU_PT + 3 * HU_F + 4 * HU_F]; } hu_e[HU_N];   /* n[0] = 0: empty */
static uint8_t hu_next;
extern uint32_t __real_func_006461B0(uint32_t, uint32_t, uint32_t, uint32_t);
#if defined(__sh__) && !defined(DC_NOSTATS)
extern int printf(const char *, ...);
/* 0: given back, 1: built and kept, 2: not of eight points or not kept.  A line at the 1st, 2nd, 4th .. 64th and every 64th */
static void hu_count(const int k) {
    static uint32_t c[3];
    c[k]++;
    const uint32_t n = c[0] + c[1] + c[2];
    if (!(n & (n < 64 ? n - 1 : 63))) printf("hulls: %lu, given back %lu, built %lu, others %lu\n", (unsigned long)n, (unsigned long)c[0], (unsigned long)c[1], (unsigned long)c[2]);
}
#else
#define hu_count(k) ((void)0)
#endif
uint32_t __wrap_func_006461B0(uint32_t in, uint32_t geom, uint32_t planes, uint32_t how) {
    static const uint8_t max[3] = { HU_PT, HU_F, HU_F }, words[3] = { 4, 3, 4 };
    const uint32_t out[3] = { geom, geom + 12, planes };
    uint32_t key[3 * HU_PT], fresh = W(in + 4) == HU_PT && W(in + 8) == 12 && how == 1;
    for (int k = 0; k < 3; k++) fresh &= W(out[k] + 4) == 0 && W(out[k] + 8) == 0x80000000u;
    if (!fresh) { hu_count(2); return __real_func_006461B0(in, geom, planes, how); }
    const uint32_t p = W(in);
    for (uint32_t i = 0; i < 3 * HU_PT; i++) key[i] = W(p + 4 * i);
    for (uint32_t e = 0; e < HU_N; e++) {
        uint32_t i = 0;
        if (!hu_e[e].n[0]) continue;
        while (i < 3 * HU_PT && hu_e[e].key[i] == key[i]) i++;
        if (i < 3 * HU_PT) continue;
        const uint32_t *v = hu_e[e].v;
        for (int k = 0; k < 3; k++) {
            const uint32_t n = hu_e[e].n[k] * words[k];
            func_005483E0(out[k], hu_e[e].cap[k] & 0x3FFFFFFFu, 4 * words[k]);
            uint32_t *const d = (uint32_t *)(uintptr_t)W(out[k]);
            for (uint32_t j = 0; j < n; j++) d[j] = v[j];
            W(out[k] + 4) = hu_e[e].n[k];
            v += max[k] * words[k];
        }
        hu_count(0);
        return 0;
    }
    __real_func_006461B0(in, geom, planes, how);
    for (int k = 0; k < 3; k++) if (!W(out[k] + 4) || W(out[k] + 4) > max[k] || W(out[k] + 8) >> 31) { hu_count(2); return 0; }   /* nothing, too much, or a block that is not the array's own */
    hu_count(1);
    const uint32_t e = hu_next;
    hu_next = (uint8_t)((e + 1) % HU_N);
    uint32_t *v = hu_e[e].v;
    for (uint32_t i = 0; i < 3 * HU_PT; i++) hu_e[e].key[i] = key[i];
    for (int k = 0; k < 3; k++) {
        const uint32_t *const s = (const uint32_t *)(uintptr_t)W(out[k]);
        hu_e[e].n[k] = W(out[k] + 4); hu_e[e].cap[k] = W(out[k] + 8);
        for (uint32_t j = 0; j < hu_e[e].n[k] * words[k]; j++) v[j] = s[j];
        v += max[k] * words[k];
    }
    return 0;
}
