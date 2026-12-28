/* Moves of the player's proxy phantom (hkpCachingShapePhantom) that nothing sees are not made (hw-proxy; host test
 * tests/asm_c/test_proxy.sh against the translated originals).
 * The game changes the proxy's shape offset through func_002115A0, which hands the offset to hkpShapePhantom::
 * setPosition (0x5DAE10) as if it were a world position: the phantom goes to (0, 0.1, 0) and back to the player twice an
 * update, and each way walks the three edge lists of the broadphase from one end of the stage to the other
 * (~260-380 us a trip, hw-rest 2026-12-24). Nothing reads the phantom there: what sees its place is the broadphase alone.
 *   func_005DAE10 / func_005DAD30 (setPosition / setTransform): position / transform stored and the AABB made as in the
 *     original; the broadphase move (func_005DA130) is only noted (px.box[], in order) when the proxy is in the state
 *     px_can() asks for.
 *   func_005DA130 from the next cast (func_005D9080): the phantom goes straight from its old place W to the new one, and
 *     its pair list is put in the order the noted trips would have left (px_made / px_ended): the list's order is the order of
 *     the cast results. A case the order rule does not cover makes the noted trips after all (dc_px_flush).
 *   Every other access to the broadphase or to the phantom makes them first: all functions of the broadphase's vtable
 *     (0x861130) and of the phantom's (0x860DD0) that read places or pairs are wrapped below. Three broadphase
 *     functions look at what they are asked first (dc_px_moved / dc_px_ray): a moved body or phantom, or a ray, whose
 *     layer does not collide with the proxy's (func_001EF830, the only filter of the world) gets the same answer
 *     wherever the proxy is.
 * Pairs = overlap and filter at any time: the game's three layer setters (func_001FAF80 for a phantom, func_001FBF60 and
 * func_001EFD40 for a body) call the world's filter update, but store the new layer before it reaches the broadphase (vtable +0x4C). The noted trips belong to the
 * old layer, so the setters themselves are wrapped as well. */
#include <stdint.h>
#define GF_ARGS uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t t0, uint32_t t1, uint32_t t2, uint32_t t3, \
    float f12, float f13, float f14, float f15, float f16, float f17, float f18, float f19
#define GF_PASS a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19
#define PX_Z 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
typedef uint32_t __attribute__((may_alias)) px_u32;
typedef uint16_t __attribute__((may_alias)) px_u16;
#define S32(a) (*(px_u32 *)(uintptr_t)(a))
#define S16(a) (*(px_u16 *)(uintptr_t)(a))
#define F32M(a) (*(const float *)(uintptr_t)(a))
#define PX_IS(word, fn, ps2) ((word) == (uint32_t)(uintptr_t)(fn) || (word) == (ps2))
extern volatile uint32_t dc_mips_argsp;   /* a wrapped function's caller has set it */
extern uint32_t func_001F3360(GF_ARGS), func_001F32E0(GF_ARGS), func_0055F450(GF_ARGS);
uint32_t __wrap_func_001EF830(uint32_t self, uint32_t a, uint32_t b);
uint32_t __real_func_005DA130(GF_ARGS); uint32_t __real_func_005DAE10(GF_ARGS); uint32_t __real_func_005DAD30(GF_ARGS);

#define PX_VT  0x00860DD0u   /* hkpCachingShapePhantom */
#define PX_SVT 0x00861130u   /* the broadphase */
#define PX_TRIPS 4
#define PX_PAIRS 24
#define PX_LIST 8
typedef struct { uint16_t lo[3], hi[3]; } px_key;
uint32_t dc_px_on;           /* the phantom whose moves are noted, 0: none */
uint32_t dc_px_sap;          /* its broadphase */
static struct {
    uint32_t n, lay;                    /* noted moves, the proxy's layer */
    uint32_t box[PX_TRIPS][8];          /* their AABBs */
    px_key k[PX_TRIPS];
    uint32_t last, lbox[8];             /* the phantom of the last real move and its AABB there (W) */
    uint32_t nl, ls[PX_LIST], ln;       /* the world's phantoms with listeners (the six at its borders); all its phantoms */
} px;
static uint32_t px_set;      /* inside func_005DAE10 / func_005DAD30: the move may be noted */

/* the broadphase's quantisation (dc_gamefast.c func_006093C0) */
__attribute__((optimize("fp-contract=off")))
static uint32_t px_q(uint32_t b, uint32_t off, uint32_t sc, uint32_t i) {
    float v = F32M(b + i) + F32M(off + i);
    v = v * F32M(sc + i);
    const float c1 = F32M(0x007792A0u + i), c2 = F32M(0x0081CB90u + i);
    v = v < c1 ? v : c1;
    v = v <= c2 ? c2 : v;
    v = v + F32M(0x00826ED0u + i);
    union { float f; uint32_t u; } w; w.f = v;
    return (w.u >> 7) & 0xFFFFu;
}
static void px_keys(uint32_t sap, uint32_t box, px_key *k) {
    for (uint32_t i = 0; i < 3; i++) {
        k->lo[i] = (uint16_t)(px_q(box, sap + 0x40, sap + 0x60, 4 * i) & 0xFFFEu);
        k->hi[i] = (uint16_t)(px_q(box + 0x10, sap + 0x50, sap + 0x60, 4 * i) | 1u);
    }
}
/* a handle's edge slots and their keys, axis i (index fields: +8/+0xA, +0/+4, +2/+6) */
static const uint8_t px_fl[3] = { 8, 0, 2 }, px_fh[3] = { 0xA, 4, 6 };
typedef struct { uint32_t a, c; px_key k; uint16_t sl[3], sh[3]; } px_ent;   /* pair {agent, collidable}, its place */
static void px_place(uint32_t sap, px_ent *e) {
    const uint32_t h = S32(sap + 0xA0) + (S32(e->c + 0x14) << 4);
    for (uint32_t i = 0; i < 3; i++) {
        const uint32_t d = S32(sap + 0xAC + 12 * i);
        e->sl[i] = S16(h + px_fl[i]); e->sh[i] = S16(h + px_fh[i]);
        e->k.lo[i] = S16(d + 4u * e->sl[i]); e->k.hi[i] = S16(d + 4u * e->sh[i]);
    }
}
/* where box k is apart from the entry on axis i: 0 together, 1 the entry is below, 2 above */
static inline uint32_t px_apart(const px_ent *e, const px_key *k, uint32_t i) {
    return e->k.hi[i] < k->lo[i] ? 1u : k->hi[i] < e->k.lo[i] ? 2u : 0u;
}
static int px_meets(const px_ent *e, const px_key *k) {
    return !(px_apart(e, k, 0) | px_apart(e, k, 1) | px_apart(e, k, 2));
}
static int px_layers(uint32_t lay) { return (int)__wrap_func_001EF830(0, lay, px.lay); }

/* phantoms with listeners: they hear of every trip that touches them, whatever the filter (func_005DAAB0, func_005E0730:
 * ended pairs are not filtered). Collected when noting starts; none can come or go without a broadphase call.
 * The list is kept from one start to the next: reading a word of each of the world's ~150 phantoms (Dragon Road night) took
 * 29 us a start, 29 starts an update. A phantom gets a listener through func_005DA530 alone, and the world's phantom list
 * is changed by func_005F0A80 / 5F0BC0 (added) and func_005F1070 / 5F11D0 (removed) alone (all stores and growth calls of
 * the executable looked at): PX_HEAR ends the list with them. One that lost its listeners is left out here. */
uint32_t dc_px_lw;           /* the world px.ls is of, 0: none */
static int px_heard(uint32_t sap, const px_key *k) {
    for (uint32_t i = 0; i < px.nl; i++) {
        px_ent e;
        e.c = px.ls[i] + 0x10;
        px_place(sap, &e);
        if (px_meets(&e, k)) return 1;
    }
    return 0;
}
static int px_listeners(uint32_t w) {
    const uint32_t n = S32(w + 0xE4);
    if (dc_px_lw == w && px.ln == n) {
        uint32_t m = 0;
        for (uint32_t i = 0; i < px.nl; i++) if (S32(px.ls[i] + 0x84)) px.ls[m++] = px.ls[i];
        px.nl = m;
        return 1;
    }
    dc_px_lw = 0; px.nl = 0;
    for (uint32_t i = 0, l = S32(w + 0xE0); i < n; i++, l += 4) {
        const uint32_t p = S32(l);
        if (i + 2 < n) __builtin_prefetch((const void *)(uintptr_t)(S32(l + 8) + 0x84));   /* (each object's word lies in a line of its own) */
        if (!p || !S32(p + 0x84)) continue;
        if (px.nl == PX_LIST) return 0;
        px.ls[px.nl++] = p;
    }
    dc_px_lw = w; px.ln = n;
    return 1;
}
/* may the moves of ph be noted: the class, broadphase and filter are the ones read here; no listener of its own; its
 * pairs are bodies (another phantom's list would lose and regain it), each with a bv tree agent (0x55F450: a cast that
 * does not read the agent, so an agent kept is as good as a new one) */
static int px_can(uint32_t ph, uint32_t w, uint32_t sap) {
    const uint32_t flt = S32(w + 0x70), n = S32(ph + 0x154);
    if (S32(ph) != PX_VT || S32(ph + 0x84) || S32(sap) != PX_SVT || S32(sap + 0x10) || !flt || n > PX_PAIRS) return 0;
    if (!PX_IS(S32(S32(flt + 8) + 0xC), func_001F32E0, 0x001F32E0u)) return 0;
    for (uint32_t i = 0, l = S32(ph + 0x150); i < n; i++, l += 8)
        if ((S32(S32(l + 4) + 0x18) & 0xFFu) != 1 || !PX_IS(S32(S32(S32(l)) + 0x1C), func_0055F450, 0x0055F450u)) return 0;
    return 1;
}
/* the AABB of the last real move is where the phantom is (setShape, removal and a new phantom at the address move it too) */
static int px_at(uint32_t ph, uint32_t sap, const px_key *k) {   /* the phantom's six edges have these keys */
    px_ent e;
    e.c = ph + 0x10;
    px_place(sap, &e);
    uint32_t d = 0;
    for (uint32_t i = 0; i < 3; i++) d |= (uint32_t)(e.k.lo[i] ^ k->lo[i]) | (uint32_t)(e.k.hi[i] ^ k->hi[i]);
    return !d;
}
static int px_known(uint32_t ph, uint32_t sap, px_key *k) {
    if (px.last != ph) return 0;
    px_keys(sap, (uint32_t)(uintptr_t)px.lbox, k);
    return px_at(ph, sap, k);
}
static void px_was(uint32_t ph, const uint32_t *box) {
    if (S32(ph) == PX_VT && !dc_px_on) {   /* (another phantom's move, trips noted: the place asked for is the proxy's) */
        px.last = ph; for (uint32_t i = 0; i < 8; i++) px.lbox[i] = box[i];
    }
}
/* A move to the six keys the phantom's edges already have: no edge leaves its slot, no pair is made or ended, nothing is
 * told to anybody (px_at below). Sensors of resting things are set to the same place every update (position, then
 * transform). Not with trips of its own noted, in a locked world or with calls queued (the original runs those at the end). */
static uint32_t px_open(uint32_t ph) {   /* the broadphase of a world where the phantom can be moved at once, or 0 */
    const uint32_t w = S32(ph + 8);
    if (!w || dc_px_on == ph || (S32(w + 0x84) | S32(w + 0x88) | S32(w + 0x80))) return 0;
    const uint32_t sap = S32(w + 0x54);
    return S32(sap) == PX_SVT && !S32(sap + 0x10) ? sap : 0;
}
static uint32_t px_move(uint32_t ph, const uint32_t *box) {   /* the original move */
    px_was(ph, box);
    return __real_func_005DA130(ph, (uint32_t)(uintptr_t)box, PX_Z);
}
/* The move itself with the keys known, no trips noted: func_005DA130 with the broadphase's update of one handle in place
 * (the two pair lists on the stack allocator, as there). */
#define PX_STK 0x00872F58u   /* the stack allocator: +0xC its top, +0x14 its start, +0x18 its end */
extern uint32_t func_005838C0(uint32_t, uint32_t), func_00583840(uint32_t, uint32_t, uint32_t), func_005F3800(uint32_t);
extern uint32_t func_00583770(uint32_t, uint32_t, uint32_t, uint32_t), func_00552AF0(uint32_t, uint32_t, uint32_t, uint32_t);
extern void dc_sap_one(uint32_t sap, uint32_t id, const uint32_t *nk, uint32_t add, uint32_t rem);
static uint32_t px_walk(uint32_t ph, uint32_t sap, const uint32_t *box, const px_key *k) {
    const uint32_t w = S32(ph + 8), a = S32(PX_STK), n = S32(w + 0x2FC), top = S32(a + 0xC), size = (n * 8 + 16) & ~15u;
    if (S32(a + 0x18) < top + 2 * size || top == S32(a + 0x14)) return px_move(ph, box);
    static volatile px_u32 l[2][4] __attribute__((aligned(16)));   /* made, ended: {data, size, capacity} (the world is locked: no second walk inside) */
    const uint32_t nk[6] = { k->lo[0], k->lo[1], k->lo[2], k->hi[0], k->hi[1], k->hi[2] };
    px_was(ph, box);
    S32(w + 0x84) = S32(w + 0x84) + 1;
    for (uint32_t i = 0; i < 2; i++) { l[i][0] = top + i * size; l[i][1] = 0; l[i][2] = n | 0x80000000u; }
    S32(a + 0xC) = top + 2 * size;
    dc_sap_one(sap, S32(ph + 0x24), nk, (uint32_t)(uintptr_t)l[0], (uint32_t)(uintptr_t)l[1]);
    if (l[0][1] | l[1][1]) {
        func_005838C0((uint32_t)(uintptr_t)l[0], (uint32_t)(uintptr_t)l[1]);
        func_00583840(S32(w + 0x58), l[1][0], l[1][1]);
        const uint32_t f = S32(w + 0x70);
        func_00583770(S32(w + 0x58), l[0][0], l[0][1], f ? f + 8 : 0);
        for (int32_t i = (int32_t)S32(ph + 0x84) - 1; i >= 0; i--) {   /* listeners that left meanwhile */
            if (S32(S32(ph + 0x80) + 4 * i)) continue;
            S32(ph + 0x84) = S32(ph + 0x84) - 1;
            for (int32_t j = i; j < (int32_t)S32(ph + 0x84); j++) { const uint32_t e = S32(ph + 0x80) + 4 * j; S32(e) = S32(e + 4); }
        }
    }
    const uint32_t locks = S32(w + 0x84) - 1;
    S32(w + 0x84) = locks;
    if (!locks && S32(w + 0x80) && !*(const uint8_t *)(uintptr_t)(w + 0x8C)) func_005F3800(w);
    for (uint32_t i = 2; i-- > 0;) {
        S32(S32(PX_STK) + 0xC) = top + i * size;
        if (!(l[i][2] & 0x80000000u)) func_00552AF0(S32(PX_STK), l[i][0], (l[i][2] & 0x3FFFFFFFu) << 3, 0x16);
    }
    return 0;
}
/* make the noted moves, one after the other as the original did. The world may be locked by now (it was not when they
 * were noted): its counters are put aside, so that the moves are made and not queued, and what is queued stays queued */
__attribute__((noinline)) void dc_px_flush(void) {
    const uint32_t ph = dc_px_on, n = px.n, sp = dc_mips_argsp;
    dc_px_on = 0; px.n = 0;
    if (!ph) return;
    const uint32_t w = S32(ph + 8);
    /* not the phantom, world and broadphase they were noted for (memory given back without destructors): nothing to move */
    if (S32(ph) != PX_VT || !w || S32(w + 0x54) != dc_px_sap) { px.last = 0; return; }
    const uint32_t l0 = S32(w + 0x84), l1 = S32(w + 0x88), q = S32(w + 0x80);
    static uint32_t box[8] __attribute__((aligned(16)));
    S32(w + 0x84) = 0; S32(w + 0x88) = 0; S32(w + 0x80) = 0;
    for (uint32_t i = 0; i < n; i++) {
        for (uint32_t k = 0; k < 8; k++) box[k] = px.box[i][k];
        px_move(ph, box);
    }
    S32(w + 0x84) = l0; S32(w + 0x88) = l1; S32(w + 0x80) = q;
    dc_mips_argsp = sp;
}
static int px_note(uint32_t ph, uint32_t box) {
    const uint32_t w = S32(ph + 8);
    if (!w) return 0;
    const uint32_t sap = S32(w + 0x54);
    if (S32(w + 0x84) + S32(w + 0x88)) return 0;
    px_key k;
    px_keys(sap, box, &k);
    if (dc_px_on && (dc_px_on != ph || px.n == PX_TRIPS || px_heard(sap, &k))) dc_px_flush();
    if (!dc_px_on) {
        px_key o;   /* (px_listeners reads every phantom of the world: last) */
        if (!px_known(ph, sap, &o) || !px_can(ph, w, sap) || !px_listeners(w) || px_heard(sap, &o) || px_heard(sap, &k)) return 0;
        dc_px_on = ph; dc_px_sap = sap; px.n = 0; px.lay = S32(ph + 0x2C);
    }
    for (uint32_t k = 0; k < 8; k++) px.box[px.n][k] = S32(box + 4 * k);
    px.k[px.n++] = k;
    return 1;
}
/* rank of an entry among the pairs one move makes or ends. The broadphase does the axes in order, min down / max up
 * (pairs made), max down / min up (ended), each run from the old edge outwards. Made at the last axis the old place was
 * apart on: below it in falling order of the upper edge, then above it in rising order of the lower edge. Ended at the
 * first axis the new place is apart on: above it in falling order of the lower edge, then below it in rising order of
 * the upper edge. */
static uint32_t px_made(const px_ent *e, const px_key *old) {
    for (int32_t i = 2; i >= 0; i--) {
        const uint32_t s = px_apart(e, old, (uint32_t)i);
        if (s) return ((uint32_t)i << 18) | (s == 1 ? 0xFFFFu - e->sh[i] : 0x10000u + e->sl[i]);
    }
    return 0;
}
static uint32_t px_ended(const px_ent *e, const px_key *new_) {
    for (uint32_t i = 0; i < 3; i++) {
        const uint32_t s = px_apart(e, new_, i);
        if (s) return (i << 18) | (s == 2 ? 0xFFFFu - e->sl[i] : 0x10000u + e->sh[i]);
    }
    return 0;
}
/* the entry is in all noted places (1), in none (0), or in some (-1) */
static int px_in(const px_ent *e) {
    uint32_t c = 0;
    for (uint32_t i = 0; i < px.n; i++) c += (uint32_t)px_meets(e, &px.k[i]);
    return c == 0 ? 0 : c == px.n ? 1 : -1;
}
/* edges with one key keep the order they arrived in: an edge that came down is behind its equals, one that came up before
 * them. The proxy's six edges go to the side the last noted trip would have left them on (a ray that sees the proxy
 * reports in this order); an edge that never left its key in w, k[0..n-1], new stays. */
static void px_ties(uint32_t sap, uint32_t ph, const px_key *w, const px_key *nk) {
    const uint32_t rec = S32(sap + 0xA0), own = S32(ph + 0x24), h = rec + (own << 4);
    for (uint32_t i = 0; i < 6; i++) {
        const uint32_t ax = i >> 1, up = i & 1, d = S32(sap + 0xAC + 12 * ax), f = up ? px_fh[ax] : px_fl[ax];
        const uint16_t key = (up ? nk->hi : nk->lo)[ax];
        uint32_t from = key;
        for (uint32_t j = px.n; j-- > 0 && from == key;) from = (up ? px.k[j].hi : px.k[j].lo)[ax];
        if (from == key) from = (up ? w->hi : w->lo)[ax];
        if (from == key) continue;
        const uint32_t step = from > key ? 1u : ~0u;
        uint32_t s = S16(h + f);
        const uint32_t me = S32(d + 4 * s);
        while (S16(d + 4 * (s + step)) == key) {   /* the list's ends have keys of their own */
            const uint32_t o = S32(d + 4 * (s + step));
            S32(d + 4 * s) = o;
            S16(rec + ((o >> 16) << 4) + f) = (uint16_t)s;   /* equal keys: the same kind of edge (lower even, upper odd) */
            s += step;
        }
        S32(d + 4 * s) = me; S16(h + f) = (uint16_t)s;
    }
}
static uint32_t px_go(uint32_t ph, uint32_t box) {   /* the next cast's move, trips noted */
    px_ent e[PX_PAIRS], *l[PX_PAIRS];
    uint32_t old[PX_PAIRS][2], rk[PX_PAIRS];
    static uint32_t nb[8] __attribute__((aligned(16)));
    const uint32_t sap = dc_px_sap, n = S32(ph + 0x154);
    px_key nk, wk;
    uint32_t c = n;
    for (uint32_t k = 0; k < 8; k++) nb[k] = S32(box + 4 * k);
    if (n > PX_PAIRS) goto trips;
    px_keys(sap, box, &nk);
    if (px_heard(sap, &nk)) goto trips;
    /* the list after the trip out: an entry not there is ended (the last one takes its place), one there stays, and has
     * to be at the new place too */
    for (uint32_t i = 0, p = S32(ph + 0x150); i < n; i++, p += 8) {
        old[i][0] = e[i].a = S32(p); old[i][1] = e[i].c = S32(p + 4);
        l[i] = &e[i];
        px_place(sap, &e[i]);
        const int in = px_in(&e[i]);
        if (in < 0 || (in && !px_meets(&e[i], &nk))) goto trips;
        rk[i] = in ? ~0u : px_ended(&e[i], &px.k[0]);
    }
    for (;;) {
        uint32_t b = 0;
        for (uint32_t i = 1; i < c; i++) if (rk[i] < rk[b]) b = i;
        if (!c || rk[b] == ~0u) break;
        c--; l[b] = l[c]; rk[b] = rk[c];
    }
    const uint32_t stay = c;
    uint32_t kept[PX_PAIRS];
    for (uint32_t i = 0; i < stay; i++) kept[i] = l[i]->c;
    /* straight to the new place */
    static uint32_t wb[8] __attribute__((aligned(16)));
    for (uint32_t k = 0; k < 8; k++) wb[k] = px.lbox[k];
    px_keys(sap, (uint32_t)(uintptr_t)wb, &wk);
    dc_px_on = 0;
    const uint32_t v0 = px_move(ph, nb), m = S32(ph + 0x154), p = S32(ph + 0x150);
    int bad = m > PX_PAIRS;
    c = stay;
    for (uint32_t i = 0; i < m && !bad; i++) {
        const uint32_t co = S32(p + 8 * i + 4);
        uint32_t j = 0;
        while (j < stay && kept[j] != co) j++;
        px_ent *q = &e[i];   /* the old entries are no longer needed */
        q->a = S32(p + 8 * i); q->c = co;
        if (j < stay) { l[j] = q; continue; }
        px_place(sap, q);
        if (px_in(q) != 0) { bad = 1; break; }
        const uint32_t r = px_made(q, &px.k[px.n - 1]);   /* made on the way back: sorted in */
        for (j = c++; j > stay && rk[j - 1] > r; j--) { rk[j] = rk[j - 1]; l[j] = l[j - 1]; }
        rk[j] = r; l[j] = q;
    }
    if (!bad) {
        for (uint32_t i = 0; i < m; i++) { S32(p + 8 * i) = l[i]->a; S32(p + 8 * i + 4) = l[i]->c; }
        px_ties(sap, ph, &wk, &nk);
        px.n = 0;
        return v0;
    }
    /* a new pair that a noted place meets as well: back to W, the list as it was there, then the trips */
    px_move(ph, wb);
    for (uint32_t i = 0; i < n; i++) {
        const uint32_t q = S32(ph + 0x150);
        for (uint32_t j = i; j < n; j++)
            if (S32(q + 8 * j + 4) == old[i][1]) {
                const uint32_t a = S32(q + 8 * j), o = S32(q + 8 * j + 4);
                S32(q + 8 * j) = S32(q + 8 * i); S32(q + 8 * j + 4) = S32(q + 8 * i + 4);
                S32(q + 8 * i) = a; S32(q + 8 * i + 4) = o;
                break;
            }
    }
    dc_px_on = ph;
trips:
    dc_px_flush();
    return px_move(ph, nb);
}
uint32_t __wrap_func_005DA130(GF_ARGS) {
    (void)a2; (void)a3; (void)t0; (void)t1; (void)t2; (void)t3;
    (void)f12; (void)f13; (void)f14; (void)f15; (void)f16; (void)f17; (void)f18; (void)f19;
    const uint32_t set = px_set;
    px_set = 0;
    const uint32_t *const box = (const uint32_t *)(uintptr_t)a1, sap = px_open(a0);
    px_key k;
    if (sap) {
        px_keys(sap, a1, &k);
        if (px_at(a0, sap, &k)) { px_was(a0, box); return 0; }
    }
    if (set && px_note(a0, a1)) return 0;
    if (sap && !dc_px_on) return px_walk(a0, sap, box, &k);
    if (dc_px_on == a0 && a0) {
        const uint32_t w = S32(a0 + 8);
        if (w && !(S32(w + 0x84) + S32(w + 0x88))) return px_go(a0, a1);
        dc_px_flush();
    }
    return px_move(a0, (const uint32_t *)(uintptr_t)a1);
}
uint32_t __wrap_func_005DAE10(GF_ARGS) { px_set = 1; const uint32_t v = __real_func_005DAE10(GF_PASS); px_set = 0; return v; }
uint32_t __wrap_func_005DAD30(GF_ARGS) { px_set = 1; const uint32_t v = __real_func_005DAD30(GF_PASS); px_set = 0; return v; }

/* a broadphase update of n handles (dc_gamefast.c func_006093C0 / func_0060A860), trips noted: made first if one of them
 * is the proxy, collides with it, or is a phantom with listeners (they hear of ended pairs whatever the filter) */
void dc_px_moved(uint32_t sap, uint32_t ids, uint32_t n) {
    if (sap != dc_px_sap) return;
    for (uint32_t i = 0; i < n; i++) {
        const uint32_t h = S32(ids + 4 * i), t = S32(h + 4), c = h + (uint32_t)(int32_t)(int8_t)(t >> 8);
        if (h == dc_px_on + 0x24 || px_layers(S32(c + 0x1C)) || ((t & 0xFFu) != 1 && S32(c - 0x10 + 0x84))) { dc_px_flush(); return; }
    }
}
/* the same update, one handle's new keys: an edge that comes to a key where the last noted trip left the proxy's stands
 * before or behind it, by who came first */
void dc_px_tie(uint32_t sap, const uint32_t *nk) {
    if (sap != dc_px_sap) return;
    const px_key *k = &px.k[px.n - 1];
    uint32_t t = 0;
    for (uint32_t i = 0; i < 3; i++) t |= (nk[i] == k->lo[i]) | (nk[3 + i] == k->hi[i]);
    if (t) dc_px_flush();
}
/* a ray (dc_gamefast.c func_00611EC0): in = the sweep's input, col = its collector */
void dc_px_ray(uint32_t sap, uint32_t in, uint32_t col) {
    extern float __wrap_func_00587280(GF_ARGS);
    if (sap != dc_px_sap) return;
    if (S32(in + 0x10) == 1 && PX_IS(S32(S32(col) + 0xC), __wrap_func_00587280, 0x00587280u)) {
        const uint32_t flt = S32(col + 8);
        if (flt && PX_IS(S32(S32(flt) + 0xC), func_001F3360, 0x001F3360u) && !px_layers(S32(S32(col + 4) + 0x24))) return;
    }
    dc_px_flush();
}
/* the same for a ray that dc_gamefast.c func_001F2890 may answer from its box: the noted moves first if it could see them */
void dc_px_see(uint32_t sap, uint32_t lay) { if (sap == dc_px_sap && px_layers(lay)) dc_px_flush(); }
/* every one of them: the noted moves first, then the function itself with the arguments (registers, FP registers, stack)
 * as they came */
#if defined(__sh__)
__asm__(".text\n.align 2\npx_first:\n"   /* r0: the function */
        "sts.l pr,@-r15\nmov.l r0,@-r15\nmov.l r4,@-r15\nmov.l r5,@-r15\nmov.l r6,@-r15\nmov.l r7,@-r15\n"
        "fmov.s fr4,@-r15\nfmov.s fr5,@-r15\nfmov.s fr6,@-r15\nfmov.s fr7,@-r15\n"
        "fmov.s fr8,@-r15\nfmov.s fr9,@-r15\nfmov.s fr10,@-r15\nfmov.s fr11,@-r15\n"
        "mov.l 1f,r1\njsr @r1\nnop\n"
        "fmov.s @r15+,fr11\nfmov.s @r15+,fr10\nfmov.s @r15+,fr9\nfmov.s @r15+,fr8\n"
        "fmov.s @r15+,fr7\nfmov.s @r15+,fr6\nfmov.s @r15+,fr5\nfmov.s @r15+,fr4\n"
        "mov.l @r15+,r7\nmov.l @r15+,r6\nmov.l @r15+,r5\nmov.l @r15+,r4\nmov.l @r15+,r0\n"
        "jmp @r0\nlds.l @r15+,pr\n.align 2\n1: .long _dc_px_flush\n");
#define PX_ANY(f) __asm__(".text\n.align 2\n.globl ___wrap_" #f "\n.type ___wrap_" #f ",@function\n___wrap_" #f ":\n" \
        "mov.l 1f,r1\nmov.l 2f,r0\nmov.l @r1,r1\ntst r1,r1\nbf 3f\njmp @r0\nnop\n3: bra px_first\nnop\n" \
        ".align 2\n1: .long _dc_px_on\n2: .long ___real_" #f "\n");
#define PX_ZERO(f, v) __asm__(".text\n.align 2\n.globl ___wrap_" #f "\n.type ___wrap_" #f ",@function\n___wrap_" #f ":\n" \
        "mov.l 4f,r1\nmov #0,r0\nmov.l r0,@r1\n" \
        "mov.l 1f,r1\nmov.l 2f,r0\nmov.l @r1,r1\ntst r1,r1\nbf 3f\njmp @r0\nnop\n3: bra px_first\nnop\n" \
        ".align 2\n1: .long _dc_px_on\n2: .long ___real_" #f "\n4: .long _" #v "\n");
#else
#define PX_ANY(f) uint32_t __real_##f(GF_ARGS); uint32_t __wrap_##f(GF_ARGS) { if (dc_px_on) dc_px_flush(); return __real_##f(GF_PASS); }
#define PX_ZERO(f, v) uint32_t __real_##f(GF_ARGS); uint32_t __wrap_##f(GF_ARGS) { v = 0; if (dc_px_on) dc_px_flush(); return __real_##f(GF_PASS); }
#endif
#define PX_EDIT(f) PX_ZERO(f, dc_sw_key)
#define PX_HEAR(f) PX_ZERO(f, dc_px_lw)
/* the other functions of the broadphase's vtable (PX_EDIT: they may change the endpoint lists, so the marks that the ray
 * cast keeps, dc_gamefast.c dc_sw_key, end with them) */
extern uint32_t dc_sw_key;
PX_EDIT(func_0060C120) PX_EDIT(func_0060D270) PX_EDIT(func_0060D610) PX_EDIT(func_0060DED0) PX_EDIT(func_0060D930)
PX_EDIT(func_0060EB50) PX_EDIT(func_0060F360) PX_EDIT(func_00611A70) PX_EDIT(func_0060F370) PX_EDIT(func_0060F460)
PX_EDIT(func_0060F490) PX_EDIT(func_0060FD70) PX_EDIT(func_0060D030) PX_EDIT(func_00614930) PX_EDIT(func_00614C00)
PX_EDIT(func_00614E50) PX_EDIT(func_00610930) PX_EDIT(func_00610960) PX_EDIT(func_00611570) PX_EDIT(func_00612FA0)
PX_EDIT(func_0060C290) PX_EDIT(func_006146E0) PX_EDIT(func_00609090)
/* the phantom's: destructor, statistics, setShape, casts of the pairs, order / type calls */
PX_ANY(func_005D9570) PX_ANY(func_005D8A50) PX_ANY(func_005D9AC0) PX_ANY(func_005DAF10) PX_ANY(func_005DAEA0) PX_ANY(func_005D9420)
PX_ANY(func_005D94C0) PX_ANY(func_005D8B90) PX_ANY(func_005D99C0) PX_ANY(func_005D9BE0)
/* its world: add / remove; a phantom gets a listener (px_listeners) */
PX_HEAR(func_005F0A80) PX_HEAR(func_005F1070) PX_HEAR(func_005F0BC0) PX_HEAR(func_005F11D0)
PX_HEAR(func_005DA530)
/* the game's layer setters: a phantom's, a body's (two; +0x20: the body, which may stand somewhere else than the broadphase has it, dc_island.c 0x5D1490) */
PX_ANY(func_001FAF80)
void dc_body_place(uint32_t b);
#define PX_BODY(f) uint32_t __real_##f(uint32_t, uint32_t); uint32_t __wrap_##f(uint32_t a0, uint32_t a1) { if (dc_px_on) dc_px_flush(); dc_body_place(S32(a0 + 0x20)); return __real_##f(a0, a1); }
PX_BODY(func_001FBF60) PX_BODY(func_001EFD40)
/* func_005D1680 (hkpRigidBody::setTransform) of a body that the game places (motion type 7 fixed, 6 keyframed) with the pose it already has: the game sends
 * it to resting platforms, traps and gates every update, and each call goes through the contact, box, broadphase and listener passes to write what is
 * there. A call is left out when it is a call made before, input for input, that changed nothing: the same matrix, the body's words up to 0x1E0, its shape's
 * first words (each as two sums) and its six broadphase keys as they were before and after that call; and nothing in it that reaches further: world not locked
 * and nothing pending (+0x84, +0x88, +0x80), no contact entry (body +0x60), no boxes of its own parts (+0x50), no contact event waiting (simulation +0x34), no
 * world listener (+0x138: func_005E3A30), and a keyframed body's island awake (func_005CF460 would wake it).
 * Not in the sum, since the step of a body at rest writes them every update: the counts for falling asleep (+0xD9..+0xDF: the call does not look at them)
 * and the time in the old centre's fourth word (+0x12C: the call keeps it).
 * The step writes 1 / its time into the fourth words of the place (+0x11C) and of the new centre (+0x13C) of every keyframed body that is awake; the call
 * sets them to the matrix's and to 0 and reads neither. They are not in the sum, and a call left out sets them, too: the memory is the call's, bit for bit.
 * (With them in the sum no keyframed body was ever left alone: 0x4E, 8 of 8 calls with an unchanged pose ran in full.) Test: tests/asm_c/test_setpose.sh. */
#define ST_N 32
extern uint32_t func_00636310(GF_ARGS), func_005D7AD0(GF_ARGS); uint32_t __real_func_005D1680(GF_ARGS);
typedef struct { uint32_t a, b; } st_sum;
static struct { uint32_t e, still; st_sum m, s, sh; px_key k; } st_c[ST_N];
static __attribute__((noinline, optimize("O2"))) st_sum st_add(st_sum s, uint32_t p_, int n8) {   /* one word changed always shows in a */
    const px_u32 *p = (const px_u32 *)(uintptr_t)p_;
    uint32_t a = s.a, b = s.b;
#define ST_1 a = (a << 1 | a >> 31) ^ *p++; b += a;
    do { __builtin_prefetch(p + 8); ST_1 ST_1 ST_1 ST_1 ST_1 ST_1 ST_1 ST_1 } while (--n8);
#undef ST_1
    s.a = a; s.b = b;
    return s;
}
static st_sum st_body(uint32_t e) {
    const uint32_t c = S32(e + 0xD8), d = S32(e + 0xDC), t = S32(e + 0x12C), p = S32(e + 0x11C), q = S32(e + 0x13C);
    st_sum s = { e, 0 };
    S32(e + 0xD8) = c & 0xFFu; S32(e + 0xDC) = 0; S32(e + 0x12C) = 0; S32(e + 0x11C) = 0; S32(e + 0x13C) = 0;
    s = st_add(s, e, 0x1E0 / 32);
    S32(e + 0xD8) = c; S32(e + 0xDC) = d; S32(e + 0x12C) = t; S32(e + 0x11C) = p; S32(e + 0x13C) = q;
    return s;
}
static int st_keys(uint32_t sap, uint32_t e, px_key *k) {   /* 1: the keys are the ones in k, which gets them */
    px_ent p; uint32_t d = 0;
    p.c = e + 0x10;
    px_place(sap, &p);
    for (uint32_t i = 0; i < 3; i++) d |= (uint32_t)(p.k.lo[i] ^ k->lo[i]) | (uint32_t)(p.k.hi[i] ^ k->hi[i]);
    *k = p.k;
    return !d;
}
#define ST_EQ(p, q) ((p).a == (q).a && (p).b == (q).b)
uint32_t __wrap_func_005D1680(GF_ARGS) {
    const uint32_t w = S32(a0 + 8), sh = S32(a0 + 0x10), ty = S32(a0 + 0xD8) & 0xFFu;
    if (ty - 6u > 1u || !w || !sh) return __real_func_005D1680(GF_PASS);
    __typeof__(&st_c[0]) const c = &st_c[a0 * 2654435761u >> 27];
    const st_sum none = { sh, ty }, m = st_add(none, a1, 2);
    if (c->e != a0 || !ST_EQ(c->m, m)) {   /* another pose */
        c->e = a0; c->m = m; c->still = 0;
        return __real_func_005D1680(GF_PASS);
    }
    const uint32_t sim = S32(w + 8), sap = S32(w + 0x54), is = S32(a0 + 0xB8);
    if (S32(w + 0x84) | S32(w + 0x88) | S32(w + 0x80) | S32(w + 0x138) | S32(a0 + 0x60) | S16(a0 + 0x50) | S32(sim + 0x34)
        || (ty == 6 && !(is && S32(is + 0x28) & 12u))
        || S32(sap) != PX_SVT || !PX_IS(S32(S32(sim) + 0x28), func_00636310, 0x00636310u) || !PX_IS(S32(S32(a0 + 0xD0) + 0x44), func_005D7AD0, 0x005D7AD0u)) {
        c->still = 0;
        return __real_func_005D1680(GF_PASS);
    }
    const st_sum s = st_body(a0), h = st_add(none, sh, 1);
    const int same = st_keys(sap, a0, &c->k) & ST_EQ(c->s, s) & ST_EQ(c->sh, h);
    if (c->still && same) { S32(a0 + 0x11C) = S32(a1 + 0x3C); S32(a0 + 0x13C) = 0; return 0; }
    c->s = s; c->sh = h;
    __real_func_005D1680(GF_PASS);
    const st_sum r = st_body(a0);
    c->still = st_keys(sap, a0, &c->k) && ST_EQ(r, s);
    return 0;
}
