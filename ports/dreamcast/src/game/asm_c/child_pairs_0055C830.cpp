/* func_0055C830 (body a, body b, input, collector, last) -- (bin2asm, no decomp source): a shape against a container of shapes: a's box in b's space, grown
 * by the sweep (input +0x50) turned into it, gives the container's child keys; every key the filter (input +8) lets through goes to the
 * dispatcher's function (table in *input) for the two types. The three debug timer entries (0x872F68, never with room) are left out.
 * A proxy that rests (an enemy that waits, the player standing) casts the same capsule from the same place along the same way at the same stage
 * mesh update after update, to the last bit: the mesh part of a cast that is seen a second time is kept (Kept), and from then on its contacts are
 * told to the collectors again without a search. The collectors and the filter are asked every time, as before.
 * Fourth lane of the box: the original adds what its stack holds there; here nothing.
 * Verification: tests/asm_c/test_phys2.sh (translation of the original against this, host). */
#include "ic.h"
typedef uint32_t u32; typedef float f32;
#define P(a) ((u32)(uintptr_t)(a))
#define W(a) (*(const u32 *)(uintptr_t)(a))
extern "C" { void func_0054D210(u32, u32, u32), func_00552AF0(u32, u32, u32, u32); }
typedef u32 (*fn3)(u32, u32, u32); typedef u32 (*fn3f)(u32, u32, u32, u32, u32, u32, u32, u32, f32); typedef u32 (*fn7)(u32, u32, u32, u32, u32, u32, u32); typedef u32 (*fn5)(u32, u32, u32, u32, u32);
#define V(o, slot) W(W(o) + (slot))
#ifdef __sh__
#define CP_BUF
#else
#define CP_BUF static   /* 32-bit addresses in the host test */
#endif
#define KEPT_N 16      /* 8 KB */
#define KEPT_KEYS 12
#define KEPT_EV 6
#define KEPT_W 50
struct Told { u32 v[8], key, start; };                  /* a contact {position, normal, distance}, its triangle; to the start collector? */
struct Kept { u32 w[KEPT_W], n, ne, k[KEPT_KEYS]; Told e[KEPT_EV]; };   /* the cast's words, the triangles that passed the filter, the contacts */
static Kept kept[KEPT_N] __attribute__((aligned(32)));
static u32 kept_tag[KEPT_N], seen_tag[32];              /* seen_tag: casts seen once */
static uint8_t kept_used[KEPT_N];
static u32 kept_at, seen_at;
struct Ear { u32 vt; u32 early; u32 to, start; Kept *k; };   /* stands before a collector and writes down what it is told */
static u32 ear_hear(u32 self, u32 ev) {
    static dc_ic_t ic;
    Ear *const s = (Ear *)(uintptr_t)self;
    Kept *const k = s->k;
    if (k->ne < KEPT_EV) {
        Told *const t = &k->e[k->ne];
        for (int i = 0; i < 8; i++) t->v[i] = W(ev + 4 * i);
        t->key = W(W(ev + 0x24) + 4); t->start = s->start;
    }
    k->ne++;
    const u32 v = ((u32 (*)(u32, u32))mips_ic(&ic, W(W(s->to) + 0xC)))(s->to, ev);
    if (W(s->to + 4) != s->early) { s->early = W(s->to + 4); k->ne = KEPT_EV + 1; }   /* (the proxy's collector never does this) */
    return v;
}
#define CAPSULE_VT 0x0085F7D0u
#define MESH_VT 0x0085F620u       /* hkpMoppBvTreeShape */
#define PROXY_COL 0x008501B0u     /* the character proxy's collector */
/* everything the answer depends on; 0: not such a cast */
static u32 kept_words(u32 a, u32 b, u32 in, u32 col, u32 last, u32 *w) {
    const u32 sa = W(a), sb = W(b);
    if (W(sa) != CAPSULE_VT || W(sb) != MESH_VT || W(col) != PROXY_COL || (last && W(last) != PROXY_COL)) return 0;
    const u32 *const s = (const u32 *)(uintptr_t)sa, *const i = (const u32 *)(uintptr_t)in;
    const u32 *m = (const u32 *)(uintptr_t)W(a + 8);
    u32 *o = w, t = 0;
    for (int c = 0; c < 3; c++, m += 4) {   /* the axes that the capsule's two points use: a turn on the spot is no change */
        const u32 p = s[8 + c], q = s[12 + c], on = (p | q) << 1;
        *o++ = p; *o++ = q;
        for (int j = 0; j < 3; j++) { const u32 x = on ? m[j] : 0; *o++ = x; t = (t << 5 | t >> 27) ^ x; }
    }
    for (int j = 0; j < 3; j++) { *o++ = m[j]; t = (t << 5 | t >> 27) + m[j]; }
    *o++ = s[4];
    for (int j = 0; j < 6; j++) { const u32 x = i[20 + j]; *o++ = x; t = (t << 5 | t >> 27) ^ x; }   /* the way, its ends */
    *o++ = i[0]; *o++ = i[1]; *o++ = i[2]; *o++ = i[26];
    *o++ = W(col + 4); *o++ = last != 0;
    const u32 code = W(sb + 0x10);
    *o++ = b; *o++ = sb; *o++ = code;
    for (int j = 4; j < 8; j++) *o++ = W(code + 4 * j);   /* the tree's place and scale */
    m = (const u32 *)(uintptr_t)W(b + 8);
    for (int j = 0; j < 4; j++, m += 4) { *o++ = m[0]; *o++ = m[1]; *o++ = m[2]; }
    t ^= b;
    return t ? t : 1;
}
/* the kept answer, if the filter still lets the same triangles through */
static int kept_tell(const Kept *k, const u32 *w, u32 a, u32 b, u32 in, u32 col, u32 last) {
    static dc_ic_t ic[3];
    u32 d = 0;
    for (int i = 0; i < KEPT_W; i++) d |= k->w[i] ^ w[i];
    if (d) return 0;
    const u32 sb = W(b), f = W(in + 8), c = ((fn3)mips_ic(&ic[0], V(sb, 0x1C)))(sb, 0, 0);
    CP_BUF uint8_t ok;
    for (u32 i = 0; i < k->n; i++) {
        ((fn7)mips_ic(&ic[1], V(f, 8)))(P(&ok), f, in, a, b, c, k->k[i] & 0x7FFFFFFFu);
        if (!ok != !(k->k[i] & 0x80000000u)) return 0;
    }
    for (u32 i = 0; i < k->ne; i++) {
        CP_BUF struct { u32 v[10], body[4]; } e __attribute__((aligned(16)));
        const Told *const t = &k->e[i];
        for (int j = 0; j < 8; j++) e.v[j] = t->v[j];
        e.v[8] = a; e.v[9] = P(e.body);
        e.body[0] = sb; e.body[1] = t->key; e.body[2] = W(b + 8); e.body[3] = b;
        const u32 to = t->start ? last : col;
        ((u32 (*)(u32, u32))mips_ic(&ic[2], V(to, 0xC)))(to, P(e.v));
    }
    return 1;
}
static void pairs(u32 a, u32 b, u32 in, u32 col, u32 last, Kept *keep);
extern "C" void func_0055C830(u32 a, u32 b, u32 in, u32 col, u32 last) {   /* argmask: 5 0 0 - */
    CP_BUF u32 w[KEPT_W];
    const u32 t = kept_words(a, b, in, col, last, w);
    if (!t) { pairs(a, b, in, col, last, 0); return; }
    for (u32 i = 0; i < KEPT_N; i++)
        if (kept_tag[i] == t && kept_tell(&kept[i], w, a, b, in, col, last)) { kept_used[i] = 1; return; }
    u32 i = 0;
    while (i < 32 && seen_tag[i] != t) i++;
    if (i == 32) { seen_tag[seen_at++ & 31] = t; pairs(a, b, in, col, last, 0); return; }
    seen_tag[i] = 0;
    for (i = 0; i < KEPT_N && kept_tag[i] != t; i++) {}   /* (its triangles have changed) */
    if (i == KEPT_N) {
        while (kept_used[kept_at & (KEPT_N - 1)]) kept_used[kept_at++ & (KEPT_N - 1)] = 0;
        i = kept_at++ & (KEPT_N - 1);
    }
    Kept *const k = &kept[i];
    kept_tag[i] = 0; k->n = k->ne = 0;
    for (int j = 0; j < KEPT_W; j++) k->w[j] = w[j];
    static u32 vt[4];
    vt[3] = P(ear_hear);
    CP_BUF Ear c, s;
    c.vt = s.vt = P(vt); c.k = s.k = k;
    c.early = W(col + 4); c.to = col; c.start = 0;
    s.early = last ? W(last + 4) : 0; s.to = last; s.start = 1;
    pairs(a, b, in, P(&c), last ? P(&s) : 0, k);
    if (k->n <= KEPT_KEYS && k->ne <= KEPT_EV) kept_tag[i] = t;
}
static void pairs(u32 a, u32 b, u32 in, u32 col, u32 last, Kept *keep) {
    static dc_ic_t ic[6];
    struct { f32 m[16], box[8]; u32 body[4]; struct { u32 p, n, cap, k[0x81]; } keys; u32 buf[0x80]; uint8_t ok; } w __attribute__((aligned(16)));
    func_0054D210(P(w.m), W(b + 8), W(a + 8));
    const u32 sa = W(a), sb = W(b);
    ((fn3f)mips_ic(&ic[0], V(sa, 0x24)))(sa, P(w.m), P(w.box), 0, 0, 0, 0, 0, *(const f32 *)(uintptr_t)(in + 4));
    {   /* 0x54F7E0: the sweep under the transposed rotation of b */
        const f32 *m = (const f32 *)(uintptr_t)W(b + 8), *v = (const f32 *)(uintptr_t)(in + 0x50);
        const f32 x = v[0], y = v[1], z = v[2];
        for (int i = 0; i < 3; i++, m += 4) {
            const f32 d = x * m[0] + y * m[1] + z * m[2];
            f32 lo = 0.0f, hi = 0.0f;
            if (!(0.0f < d)) lo = d;
            if (0.0f <= d) hi = d;
            w.box[i] += lo; w.box[4 + i] += hi;
        }
    }
    w.keys.p = P(w.keys.k); w.keys.n = 0; w.keys.cap = 0x80000080u;
    ((fn3)mips_ic(&ic[1], V(sb, 0x30)))(sb, P(w.box), P(&w.keys));
    const u32 *k = (const u32 *)(uintptr_t)w.keys.p, *const e = k + w.keys.n;
    const u32 row = W(W(a) + 0xC) << 5;
    w.body[3] = b; w.body[2] = W(b + 8);
    const u32 c = ((fn3)mips_ic(&ic[2], V(sb, 0x1C)))(sb, 0, 0);
    for (; k != e; k++) {
        const u32 f = W(in + 8);
        ((fn7)mips_ic(&ic[3], V(f, 8)))(P(&w.ok), f, in, a, b, c, *k);
        if (keep) { if (*k >> 31) keep->n = KEPT_KEYS; if (keep->n < KEPT_KEYS) keep->k[keep->n] = *k | (w.ok ? 0x80000000u : 0); keep->n++; }
        if (!w.ok) continue;
        const u32 s = ((fn3)mips_ic(&ic[4], V(c, 0x1C)))(c, *k, P(w.buf));
        w.body[1] = *k; w.body[0] = s;
        const u32 d = W(in), t = *(const uint8_t *)(uintptr_t)(W(s + 0xC) + row + d + 0x1A0);
        ((fn5)mips_ic(&ic[5], W(d + t * 20 + 0x9AC)))(a, P(w.body), in, col, last);
    }
    if (!(w.keys.cap & 0x80000000u)) func_00552AF0(W(0x872F58), w.keys.p, (w.keys.cap & 0x3FFFFFFFu) << 2, 0x16);
}
