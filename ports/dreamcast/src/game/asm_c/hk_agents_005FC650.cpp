/* func_005FC650 (agent list, -, input, child container of b, sorted child keys or 0, result) -- Havok: the agents of a shape against the
 * children of a compound shape: the list (entries of 16 bytes each by key, in pool blocks) and the keys are walked together into a new
 * list: agents whose key is gone are removed, new keys get one, and each agent then finds its contacts, or, with a kept separation the
 * step cannot have closed, only keeps them. No keys: the list stays as it is.
 * Entry: kind (0 filtered out, 1, 2 / 3 plain, 4 / 5 with a separation; odd: bodies swapped; 6 old style), type, flag, size, -, key, time.
 * Left out: the profiling stream (never on, see 005F4B60) and a separation of kind 4 the original works out and does not use.
 * Verification: tests/asm_c/test_hkagents.sh (translated original against this, host). */
#include "hk_call.h"
extern "C" {
u32 func_00552420(u32, u32); u32 func_00552630(u32, u32, u32); u32 func_005483E0(u32, u32, u32); u32 func_005FB340(u32, u32, u32);
u32 func_0054D000(u32, u32); u32 func_0054D210(u32, u32, u32); u32 func_0054DD50(u32, u32, f32);
}
enum { BLOCK = 12, ROOM = 0x1A1 };
struct sides { u32 A[4], B[4]; f32 a[32], b[32]; } __attribute__((aligned(16)));

IN u32 grab(void) {   /* a pool block */
    const u32 mem = U32(0x872F58), h = U32(mem + 0x84); u32 r = h;
    if (h) { U32(mem + 0x88) = U32(mem + 0x88) - 1; U32(mem + 0x84) = U32(h); } else r = func_00552420(mem, BLOCK);
    if (r) U32(r) = 0;
    return r;
}
IN void release(u32 b) {
    const u32 mem = U32(0x872F58); const s32 n = (s32)U32(mem + 0x88);
    if (n < (s32)U32(mem + 0x20)) { U32(mem + 0x88) = (u32)n + 1; U32(b) = U32(mem + 0x84); U32(mem + 0x84) = b; } else func_00552630(mem, BLOCK, b);
}
static __attribute__((noinline)) void room(u32 list, s32 n) {
    const s32 cap = (s32)(U32(list + 8) & 0x3FFFFFFFu); if (cap < n) func_005483E0(list, (u32)(n < 2 * cap ? 2 * cap : n), 4);
}
IN u32 copy(u32 d, u32 s) { const u32 all = U8(s + 3), e = s + all; s32 n = all >> 4; do { cp4(FP(d), FP(s)); d += 16; s += 16; } while (--n > 0); return e; }
static __attribute__((noinline)) void swapped(const hk_in *i, hk_in *o) {   /* func_005FC5D0 */
    o->a = i->b; o->b = i->a; o->env = i->env; o->pad54[0] = i->pad54[0]; o->mgr = i->mgr;
    o->v[0] = -i->v[0]; o->v[1] = -i->v[1]; o->v[2] = -i->v[2]; o->v[3] = i->v[3]; func_0054D000(P(o->m), P(i->m));
}
static __attribute__((noinline)) void at_start(const hk_in *i, sides *s, hk_in *o) {   /* func_005FC4E0: bodies at the step's start */
    const u32 a = i->a, b = i->b; const f32 t = *FP(i->env + 0x50);
    func_0054DD50(U32(a + 8) + 0x40, P(s->a), t); func_0054DD50(U32(b + 8) + 0x40, P(s->b), t);
    o->a = P(s->A); o->b = P(s->B); o->mgr = i->mgr; o->env = i->env;
    s->A[0] = U32(a); s->A[1] = U32(a + 4); s->A[2] = P(s->a); s->A[3] = a; s->B[0] = U32(b); s->B[1] = U32(b + 4); s->B[2] = P(s->b); s->B[3] = b;
    func_0054D210(P(o->m), P(s->a), P(s->b));
}
static __attribute__((noinline)) void flip(u32 res, u32 c0, f32 toi) {   /* contacts found with the bodies swapped */
    for (f32 *p = FP(c0); P(p) < U32(res); p += 12) {
        const f32 w = p[7]; p[0] = p[0] + p[4] * w; p[1] = p[1] + p[5] * w; p[2] = p[2] + p[6] * w; p[3] = p[3] + w * w;
        p[4] = -p[4]; p[5] = -p[5]; p[6] = -p[6];
    }
    f32 *q = FP(res + 0x3020); if (toi == q[4]) return;
    q[0] = -q[0]; q[1] = -q[1]; q[2] = -q[2];
    const u32 t = res + 0x3038, n = U8(res + 0x3042), x = U8(res + 0x3040), y = U8(res + 0x3041);
    U8(res + 0x3042) = (uint8_t)(n << 4 | n >> 4); U8(res + 0x3040) = (uint8_t)y; U8(res + 0x3041) = (uint8_t)x;
    const u32 u = t + 2 * (x + y - 1); const uint16_t k = U16(t); U16(t) = U16(u); U16(u) = k;
    if ((x & y) == 2) { const uint16_t l = U16(t + 2); U16(t + 2) = U16(t + 4); U16(t + 4) = l; }
}

extern "C" void func_005FC650(u32 list, u32, u32 inp, u32 kids, const u32 *keys, u32 res) {   /* argmask: 6 0 0 - */
    struct { f32 shape[128]; u32 pend[4 + 0x1000 / 4]; hk_in in, sw, s4, s5; sides e4, e5; u32 child[4]; } w __attribute__((aligned(16)));
    u32 ok[4]; const u32 pend = U32(res + 0x3080);
    if (!pend && ((u32 (*)(u32))VSLOT(kids, 0x24))(kids)) { w.pend[0] = P(w.pend) + 0x408; w.pend[1] = P(w.pend) + 8; U32(res + 0x3080) = P(w.pend); }
    else U32(res + 0x3080) = 0;
    for (int i = 0; i < 7; i++) cp4((f32 *)&w.in + 4 * i, FP(inp) + 4 * i);
    const u32 whole = w.in.b, env = w.in.env, disp = U32(env); bool have4 = false, have5 = false;
    w.child[3] = whole; w.child[2] = U32(whole + 8); w.in.b = P(w.child);
    u32 out = grab(), d = out + 0x10, cur = U32(U32(list)); s32 next = 1, done = 0;
    u32 s = cur + 0x10, end = s + U32(cur);
#define CHILD() (w.child[0] = ((fn3)VSLOT(kids, 0x1C))(kids, key, P(w.shape)), w.child[1] = key)
    for (;;) {
        u32 key;
        if (!keys) { key = U32(s + 8); s = copy(d, s); }
        else {
            key = *keys; const u32 k = U32(s + 8);
            if (k < key) {   /* its child is no longer near */
                const u32 e = s; s += U8(s + 3);
                ((fn5)target(AGENT(disp, U8(e + 1), AG_REMOVE)))(e, (U8(e) & 0xE) == 4 ? e + 0x20 : e + 0x10, w.in.mgr, U32(res + 4), disp);
                goto step;
            }
            keys++;
            if (k == key) s = copy(d, s);
            else {   /* a new one */
                const u32 f = U32(env + 8);
                ((fn7)VSLOT(f, 8))(P(ok), f, env, U32(inp), U32(inp + 4), kids, key);
                if (*(signed char *)ok) {
                    CHILD(); U32(d + 4) = (u32)-1; U32(d + 8) = key;
                    const u32 pair = disp + U32(U32(w.in.a) + 0xC) * 32 + U32(w.child[0] + 0xC), type = U8(pair + (U32(env + 0x10) ? 0x12B0 : 0xEB0));
                    U8(d + 1) = (uint8_t)type; U8(d + 2) = 0;
                    const hk_in *i = &w.in; u32 turned = 0;
                    if (AGENT(disp, type, AG_SWAP) == 2) { swapped(&w.in, &w.sw); i = &w.sw; turned = 1; }
                    u32 body = d + 0x10;
                    if (AGENT(disp, type, AG_TOI)) {
                        U8(d) = (uint8_t)(turned + 4); body = d + 0x20; U32(d + 0xC) = 0xBF800000u;
                        U32(d + 0x10) = 0; U32(d + 0x14) = 0; U32(d + 0x18) = 0; U32(d + 0x1C) = 0;
                    } else U8(d) = (uint8_t)(turned + 2);
                    U8(d + 3) = (uint8_t)(((fn3)target(AGENT(disp, type, AG_CREATE)))(P(i), d, body) - d);
                } else { U32(d) = 0; U32(d + 4) = (u32)-1; U32(d + 8) = key; U8(d + 3) = 0x10; }
            }
        }
        {
            const u32 e = d, kind = U8(d);
            if (kind < 2) d += 0x10;
            else if (kind < 4) {
                hk_in *i = &w.in; if (kind == 3) { i = &w.sw; swapped(&w.in, i); }
                CHILD(); const f32 toi = *FP(res + 0x3030); const u32 c0 = U32(res);
                d = ((fn5)target(AGENT(disp, U8(e + 1), AG_COLLIDE)))(P(i), e, e + 0x10, 0, res); U8(e + 3) = (uint8_t)(d - e);
                if (kind == 3) flip(res, c0, toi);
            } else if (kind < 6) {
                const bool sw = kind == 5; hk_in *i = &w.in; if (sw) { i = &w.sw; swapped(&w.in, i); }
                f32 *t = FP(e + 0xC); const f32 was = t[0], now = *FP(env + 0x54); f32 sep;
                const bool stale = was != *FP(env + 0x50) && (sw || was < now);
                if (stale && !U32(U32(env + 0x60) + 0x10)) {
                    t[0] = now; sep = (sw ? 0.5f : 0.1f) * *FP(U32(env + 0x60) + 0x14);
                    U32(e + 0x10) = 0; U32(e + 0x14) = 0; U32(e + 0x18) = 0; t[4] = sep;
                } else {
                    if (stale) {
                        hk_in *o = sw ? &w.s5 : &w.s4; sides *b = sw ? &w.e5 : &w.e4; bool *have = sw ? &have5 : &have4;
                        if (!*have) { *have = true; at_start(i, b, o); }
                        CHILD(); u32 *c = sw ? b->A : b->B; c[0] = w.child[0]; c[1] = key;
                        ((fn4)target(AGENT(disp, U8(e + 1), AG_NORMAL)))(P(o), e, e + 0x20, e + 0x10);
                    }
                    t[0] = now;
                    sep = t[4] - (i->v[3] + dot3(i->v, t + 1));
                    if (!(sep < *FP(env + 4))) {
                        t[4] = sep;
                        if (!U8(e + 2)) d += U8(e + 3);
                        else { d = ((fn5)target(AGENT(disp, U8(e + 1), AG_KEEP)))(e, e + 0x20, i->mgr, U32(res + 4), disp); U8(e + 3) = (uint8_t)(d - e); }
                        goto step;
                    }
                }
                i->sep = sep; CHILD(); const f32 toi = *FP(res + 0x3030); const u32 c0 = U32(res);
                d = ((fn5)target(AGENT(disp, U8(e + 1), AG_COLLIDE)))(P(i), e, e + 0x20, e + 0x10, res); U8(e + 3) = (uint8_t)(d - e);
                if (sw) flip(res, c0, toi);
            } else if (kind == 6) {
                CHILD(); const u32 o = U32(e + 0x10); ((fn5)VSLOT(o, 0x20))(o, w.in.a, P(w.child), env, res); d = e + 0x20;
            }
        }
    step:
        if (s == end) {
            if (cur) release(cur);
            if (next >= (s32)U32(list + 4)) break;
            cur = U32(U32(list) + 4 * (u32)next++); s = cur + 0x10; end = s + U32(cur);
        }
        const u32 used = d - (out + 0x10); U32(out) = used;
        if (U8(s + 3) + used < ROOM) continue;
        if (done >= next) {   /* more blocks than read so far: a place for one before the next to read */
            const s32 n = (s32)U32(list + 4) + 1; room(list, n);
            u32 *p = (u32 *)FP(U32(list)) + next; for (s32 i = n - 1 - next - 1; i >= 0; i--) p[i + 1] = p[i];
            U32(list + 4) = (u32)n; next++;
        }
        U32(U32(list) + 4 * (u32)done++) = out; out = grab(); d = out + 0x10;
    }
    U32(out) = d - (out + 0x10); room(list, done + 1); U32(list + 4) = (u32)done + 1; U32(U32(list) + 4 * (u32)done) = out;
    w.in.b = whole;
    const u32 p = U32(res + 0x3080); if (p && p + 0x408 < U32(p)) func_005FB340(P(&w.in), kids, res);
    U32(res + 0x3080) = pend;
}
