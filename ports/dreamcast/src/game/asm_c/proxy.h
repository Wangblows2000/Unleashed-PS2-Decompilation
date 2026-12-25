/* Character proxy (Havok hkpCharacterProxy, 0x20F630 - 0x212500). self: + 0x3C, + 0x44 / + 0x48 distances, + 0x40 planes the user may add,
 * + 0x4C .. 0x58 friction, + 0x5C recovery speed, + 0x60 slope cosine, + 0x70 up, + 0x80 surface speed, + 0xB4 / 0xB8 listeners (count, list), + 0xC0 velocity,
 * + 0xD0 contacts {list, count, capacity}. A contact is 48 bytes: position, normal and distance, + 0x20 / + 0x28 the two bodies. */
#pragma once
#include "vec3.h"
#include "ic.h"
typedef int32_t s32;
#define W(a) (*(u32 *)(uintptr_t)(a))
#define F(a) (*(f32 *)(uintptr_t)(a))
#define S8(a) (*(int8_t *)(uintptr_t)(a))
#define U8(a) (*(uint8_t *)(uintptr_t)(a))
#define P(p) ((u32)(uintptr_t)(p))
#define NOI __attribute__((noinline))
#define HEAP_ W(0x00872F58u)      /* the thread's memory object: + 0xC top, + 0x14 / + 0x18 the block */
#define EPS2 0x1p-23f
extern "C" {
u32 func_00552AF0(u32 m, u32 p, u32 size, u32 kind), func_005484A0(u32 arr, u32 size), func_005483E0(u32 arr, u32 n, u32 size);
u32 func_002130D0(u32 self, u32 contact), func_00213140(u32 self, u32 contact), func_002131D0(u32 self, u32 body), func_00213050(u32 self, u32 contacts, u32 in);
u32 func_00587870(u32 col), func_005B1620(u32 in, u32 out);
u32 func_001FDD40(u32 arr, u32 flag), hkpAllCdPointCollector_Construct2(u32 col), hkpCdPointCollector_Construct3(u32 col, u32 flag);
u32 func_002100B0(u32 self, u32 plane, u32 contact, f32 dt), func_002103B0(u32 self, u32 planes, u32 i, u32 up, f32 slope), func_00210010(u32 self, u32 contact);
f32 func_0020FDF0(u32 self, u32 a, u32 b);
u32 func_0020F630(u32 self, u32 start, u32 cast);
}
struct Arr { u32 p, n, cap, saved; };     /* a list on the memory object's stack */
struct Vec { f32 v[4]; };
struct Collector { u32 vt; f32 early; u32 pad[2]; u32 hits, n; u32 rest[0x188 / 4]; u32 self; u32 pad2[3]; u32 in_p, in_n, in_cap, pad3; u32 in[0x180 / 4]; u32 owner; u32 pad4[3]; };
struct Solver { Vec push, vel, speed, up; f32 dt, dt_min; u32 planes, n; };
struct Solved { Vec vel, pos; f32 dt; u32 touched; u32 pad[2]; };

V_INL void copy_contact(u32 d_, u32 s_) { u32 *d = (u32 *)(uintptr_t)d_; const u32 *s = (const u32 *)(uintptr_t)s_; for (int i = 0; i < 12; i++) d[i] = s[i]; }
V_INL f32 dot3(const f32 *a, const f32 *b) { return a[1] * b[1] + a[0] * b[0] + a[2] * b[2]; }
V_INL u32 stack_get(u32 bytes) {
    const u32 m = HEAP_, n = (bytes + 0x10) & ~15u, p = W(m + 0xC), e = p + n;
    if (__builtin_expect(W(m + 0x18) < e, 0)) { static dc_ic_t ic; return ((u32 (*)(u32, u32))mips_ic(&ic, W(W(m) + 0x1C)))(m, n); }
    W(m + 0xC) = e;
    return p;
}
V_INL void arr_get(Arr &a, u32 cap, u32 size) { a.p = a.saved = stack_get(cap * size); a.cap = cap | 0x80000000u; }
/* the list's stack memory goes back; a list that grew onto the heap is freed */
V_INL void arr_drop(Arr &a, u32 size) {
    const u32 m = HEAP_;
    W(m + 0xC) = a.saved;
    if (a.saved == W(m + 0x14)) { static dc_ic_t ic; ((u32 (*)(u32, u32))mips_ic(&ic, W(W(m) + 0x20)))(m, a.saved); }
    if (!(a.cap & 0x80000000u)) func_00552AF0(HEAP_, a.p, (a.cap & 0x3FFFFFFFu) * size, 0x16);
}
V_INL void arr_need(Arr &a, u32 n, u32 size) {   /* room for n at least */
    const s32 cap = (s32)(a.cap & 0x3FFFFFFFu);
    if (cap < (s32)n) func_005483E0(P(&a), (s32)n < cap * 2 ? (u32)cap * 2 : n, size);
}
V_INL void contact_push(u32 self, u32 c) {
    func_002130D0(self, c);
    if (W(self + 0xD4) == (W(self + 0xD8) & 0x3FFFFFFFu)) func_005484A0(self + 0xD0, 0x30);
    const u32 n = W(self + 0xD4);
    W(self + 0xD4) = n + 1;
    copy_contact(W(self + 0xD0) + n * 48, c);
}
V_INL u32 body_of(u32 contact) { const u32 c = W(contact + 0x28); return S8(c + 0x18) == 1 ? c + S8(c + 0x10) : 0; }
/* velocity of the body at the contact (0x20FF60) */
V_INL void point_velocity(u32 b, const f32 *p, f32 *o) {
    const f32 *c = (const f32 *)(uintptr_t)(b + 0x130), *l = (const f32 *)(uintptr_t)(b + 0x1A0), *w = l + 4;
    const f32 x = p[0] - c[0], y = p[1] - c[1], z = p[2] - c[2];
    o[0] = (w[1] * z - w[2] * y) + l[0]; o[1] = (w[2] * x - w[0] * z) + l[1]; o[2] = (w[0] * y - w[1] * x) + l[2]; o[3] = 0.0f + l[3];
}
V_INL void collector_make(Collector &c, u32 self) {
    hkpAllCdPointCollector_Construct2(P(&c));
    c.vt = 0x008501B0u;
    c.in_p = P(c.in); c.in_n = 0; c.in_cap = 0x80000008u;
    c.self = self; c.owner = W(self + 0xBC);
}
V_INL void collector_drop(Collector &c) { c.vt = 0x008501B0u; func_001FDD40(P(&c.in_p), 0xFFFFFFFFu); hkpCdPointCollector_Construct3(P(&c), 0); }
V_INL void collector_tell(Collector &c) {   /* the listeners hear of every body the start position is in */
    for (s32 i = 0; i < (s32)c.in_n; i++) { const u32 b = W(c.in_p + i * 48 + 0x28); func_002131D0(c.self, W(b + S8(b + 0x10) + 0xC)); }
}
/* the planes of all contacts, with the additional ones for slopes that are too steep */
V_INL void planes_make(u32 self, Arr &a, u32 n, const f32 *now, f32 dt) {
    for (u32 i = 0; (s32)i < (s32)n; i++) {
        func_002100B0(self, a.p + i * 64, W(self + 0xD0) + i * 48, now ? dt - *now : 0.0f);
        func_002103B0(self, P(&a), i, self + 0x70, F(self + 0x60));
    }
    const u32 cap = a.cap & 0x3FFFFFFFu, more = W(self + 0x40);
    if (cap - a.n < more) arr_need(a, more + a.n, 64);
}
V_INL void solver_surface(Solver &s, u32 self) {
    for (int i = 0; i < 4; i++) { s.push.v[i] = 0.0f; s.up.v[i] = F(self + 0x70 + 4 * i); s.speed.v[i] = F(self + 0x80); }
}
V_INL bool near3(const f32 *a, const f32 *b) {
    const f32 e = F(0x00870124u);
    for (int i = 0; i < 3; i++) if (!(__builtin_fabsf(a[i] - b[i]) <= e)) return false;
    return true;
}
