/* func_000E48A0 (task-tree walk) part of tests/asm_c/test_gamefast.sh: the translated original (mips2c of the decomp
 * asm fallback) and the native walker run from identical random task trees; every virtual call goes to a recording
 * stub (slot, all 16 argument registers, the wide-resolve upper halves) whose scripted effects (flag changes, child
 * destroy = unlink, child spawn, pause bits, may-update result) are a pure function of the call's position and
 * arguments, so both runs evolve alike exactly when they make the same calls. Compared: call traces, the PS2 memory
 * window, the return value. PS2 addresses: the window 0x00700000-0x01100000 is mapped at its own address. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <sys/mman.h>
typedef uint8_t u8; typedef uint32_t u32; typedef uint64_t u64; typedef float f32;
#define WLO 0x00700000u
#define WSZ 0x00A00000u
#define TASK_MAIN 0x00872CD8u
#define TASK_DEPTH 0x00872CE0u
#define TASK_INIT 0x00872C48u
#define MAINT 0x00877120u
#define VTB 0x00880000u    /* vtables: 8 kinds x 0x40 */
#define HEAP 0x01000000u   /* task nodes, 0x40 each */
#define M32(a) (*(volatile u32 *)(uintptr_t)(a))
#define M16(a) (*(volatile uint16_t *)(uintptr_t)(a))
#define MF(a) (*(volatile float *)(uintptr_t)(a))
extern "C" {
extern u32 h_sp;
u32 func_000E48A0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 __wrap_func_000E48A0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 __real_func_000E48A0(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14,
                         f32 f15, f32 f16, f32 f17, f32 f18, f32 f19) {
    return func_000E48A0(a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
}
}
/* ---- trace + scripted callee effects ---- */
static u32 tr[1 << 20]; static u32 ntr, ncall, heap_top;
static u64 seedv;
static void T(u32 w) { if (ntr < (1u << 20)) tr[ntr++] = w; }
static u32 fbits(f32 f) { u32 u; memcpy(&u, &f, 4); return u; }
static u32 hsh(u32 a, u32 b) { u64 x = seedv ^ ((u64)a << 32 | b); x ^= x >> 33; x *= 0xff51afd7ed558ccdull; x ^= x >> 33; x *= 0xc4ceb9fe1a85ec53ull; x ^= x >> 33; return (u32)x; }
static u32 node_new(u32 parent, u32 kind);
static int no2;   /* test_task: trees without flag bit 2 (its may-update call is always out of line) */
static uint16_t fbit(u32 h) { const u32 k = h % 6; return no2 && k == 1 ? 0 : (uint16_t)(1u << k); }
static void unlink_node(u32 n) {   /* parent pointer at +0x24 (harness field) */
    u32 p = M32(n + 0x24); if (!p) return;
    u32 *pp = (u32 *)(uintptr_t)(p + 0x14);
    while (*pp && *pp != n) pp = (u32 *)(uintptr_t)(*pp + 0xC);
    if (*pp == n) *pp = M32(n + 0xC);
    M32(n + 0x24) = 0; M16(n + 4) = 0xDEAD;
}
static u32 stub(u32 slot, u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14,
                f32 f15, f32 f16, f32 f17, f32 f18, f32 f19) {
    T(0xCA11 << 16 | slot); T(a0); T(a1); T(a2); T(a3); T(t0); T(t1); T(t2); T(t3);
    T(fbits(f12)); T(fbits(f13)); T(fbits(f14)); T(fbits(f15)); T(fbits(f16)); T(fbits(f17)); T(fbits(f18)); T(fbits(f19));
    u32 h = hsh(++ncall, a0 ^ slot);
    switch (slot) {
    case 0x08: {   /* deleting dtor: children first (their own dtors), then unlink */
        u32 c;
        while ((c = M32(a0 + 0x14)) != 0 && (h & 1)) { unlink_node(c); }
        unlink_node(a0);
        return h & 0x10;
    }
    case 0x10:     /* start: sometimes sets state bits */
        if ((h & 7) == 0) M16(a0 + 4) |= fbit(h >> 3);
        if ((h & 0x3F) == 1) M16(a0 + 4) |= 0x8000;
        return h & 0x100;
    case 0x1C:     /* may update */
        if ((h & 0x1F) == 3) M16(MAINT + 0x20) ^= (uint16_t)(1u << ((h >> 5) & 3));
        return (h >> 8) & 1 ? (h | 1) : 0;
    case 0x64:     /* test_sw: the switch-state change virtual may flip the current state byte */
        if (h & 1) *(volatile u8 *)(uintptr_t)(a0 + 0xB5) ^= 1;
        return h;
    case 0x14:     /* update: flag changes on itself / a child / a sibling, a new child, depth word read */
        T(M32(TASK_DEPTH));
        if ((h & 0xF) == 0) M16(a0 + 4) |= fbit(h >> 4);
        if ((h & 0xF) == 1 && M32(a0 + 0x14)) M16(M32(a0 + 0x14) + 4) |= fbit(h >> 4);
        if ((h & 0xF) == 2 && M32(a0 + 0xC)) M16(M32(a0 + 0xC) + 4) |= 0x20;
        if ((h & 0x1F) == 3 && heap_top < HEAP + 0xF0000) node_new(a0, h >> 20);
        if ((h & 0x3F) == 4) M16(a0 + 0x1A) = (uint16_t)(h >> 16);
        /* tasks leaving and joining the list being walked: the next sibling, itself, its first child; a new last sibling */
        if ((h & 0x3F) == 5 && M32(a0 + 0xC) && M32(M32(a0 + 0xC) + 0x24)) unlink_node(M32(a0 + 0xC));
        if ((h & 0x3F) == 6) unlink_node(a0);
        if ((h & 0x3F) == 7 && M32(a0 + 0x14)) unlink_node(M32(a0 + 0x14));
        if ((h & 0x3F) == 8 && M32(a0 + 0x24) && heap_top < HEAP + 0xF0000) node_new(M32(a0 + 0x24), h >> 20);
        /* an input byte / the enable byte of a later may-update */
        if ((h & 0xF) == 9) *(volatile u8 *)(uintptr_t)(0x00880300u + (h >> 8 & 15)) ^= 1;
        if ((h & 0x3F) == 10 && M32(a0 + 0xC) && M32(M32(a0 + 0xC) + 0xAC)) *(volatile u8 *)(uintptr_t)(M32(a0 + 0xC) + 0xB4) ^= 1;
        return h & 0x200;
    }
    return 0;
}
#define STUB(S) static u32 s_##S(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, \
    f32 f14, f32 f15, f32 f16, f32 f17, f32 f18, f32 f19) { return stub(S, a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19); }
STUB(0x08) STUB(0x10) STUB(0x14) STUB(0x1C) STUB(0x64)
/* test_tt: the timer owner's expiry virtual (decomp func_0010C0E0 passes (owner, value) only): may flip the owner's
 * first byte, cut a tree node's right subtree or rewrite the head timer of another owner's list (seen by the walk
 * later) */
static u32 tt_own[32], tt_nown;
static u32 s_tv(u32 a0, u32 a1, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {
    T(0xCA110070u); T(a0); T(a1);
    const u32 h = hsh(++ncall, a0 ^ a1);
    if ((h & 3) == 0) *(volatile u8 *)(uintptr_t)a0 ^= 1;
    if ((h & 0x30) == 0x10) M32(0x00E40100u + 0x20 * ((h >> 12) % 41) + 4) = 0;   /* a node's right subtree gone */
    if ((h & 0xC) == 0 && tt_nown) {
        const u32 o = tt_own[(h >> 8) % tt_nown], n = M32(o + 0x24);
        if (n != o + 0x20) *(volatile f32 *)(uintptr_t)(n + 8) = (f32)((int32_t)(h >> 16) % 5) * 0.25f;
    }
    return h;
}
static u32 s_rf(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);   /* test_rc stubs */
static u32 s_rc(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
static f32 s_swc(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);   /* test_sw3 stubs */
static u32 s_wrc(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
static u32 s_wrf(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
static u32 s_sal(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
static u32 s_sfr(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
static u32 s_gcs(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);   /* test_ray stubs */
static u32 s_flt(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
static u32 s_sray(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
static u32 s_scol(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
/* test_cab stubs */
static u32 s_cba(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
static u32 s_cbf(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
static u32 s_cbcont(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
static u32 s_cbaabb(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
static u32 s_cbfirst(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
static u32 s_cbnext(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
static u32 s_cbchild(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
static u32 s_cbvalid(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
/* test_bpu stubs */
static u32 s_bubp(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
static u32 s_bualloc(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
static u32 s_bufree(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
static u32 s_butask(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
extern "C" u32 func_001F3360(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
extern "C" u32 func_001F7B00(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
extern "C" u32 func_000D51A0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) { return 1; }
/* The vtable words of a disc are linked addresses (tools/make_psdata.py --fnptr): LK(f) in most runs, the PS2 address in
 * the rest. The natives must answer both in place: calls of the native pass that went out of line are counted. */
#define LK(f) ((u32)(uintptr_t)(f))
extern "C" u32 func_00611EC0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
extern "C" u32 __wrap_func_00611EC0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
extern "C" f32 func_00587280(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
extern "C" f32 __wrap_func_00587280(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
static int noresolve_;   /* the resolves are not traced */
static int native_; static long ool_yes, ool_sw, ool_flt, tr_yes, tr_sw, tr_flt;
static u32 n_sw(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14, f32 f15, f32 f16, f32 f17, f32 f18, f32 f19) {
    const int on = *(volatile int8_t *)(uintptr_t)(a0 + 0xB4) != 0;
    if (!on || (*(u8 *)(uintptr_t)M32(a0 + 0xAC) == 1 || *(u8 *)(uintptr_t)M32(a0 + 0xB0) == 1) == *(volatile int8_t *)(uintptr_t)(a0 + 0xB5)) ool_sw++;   /* no change of state: had to be in place */
    return func_001F7B00(a0, a1, a2, a3, t0, t1, t2, t3, f12, f13, f14, f15, f16, f17, f18, f19);
}
static void *resolve(u32 addr) {   /* vtable words: linked addresses, PS2 addresses, 0x00100000 | slot */
    if (addr == LK(func_001F7B00)) addr = 0x001F7B00;
    if (addr == LK(func_000D51A0)) addr = 0x000D51A0;
    if (addr == LK(func_001F3360)) addr = 0x001F3360;
    if (addr == LK(func_00611EC0)) addr = 0x00611EC0;
    if (addr == LK(func_00587280)) addr = 0x00587280;
    switch (addr) {
    case 0x001F7B00: if (native_) return (void *)n_sw; tr_sw++; return (void *)func_001F7B00;   /* test_task, test_sw: translated */
    case 0x000D51A0: ++*(native_ ? &ool_yes : &tr_yes); return (void *)func_000D51A0;
    case 0x00100008: return (void *)s_0x08; case 0x00100010: return (void *)s_0x10;
    case 0x00100014: return (void *)s_0x14; case 0x0010001C: return (void *)s_0x1C;
    case 0x00100064: return (void *)s_0x64;   /* test_sw: switch-state change virtual */
    case 0x00100070: return (void *)s_tv;     /* test_tt: timer expiry virtual */
    case 0x00100074: return (void *)s_rf;     /* test_rc: another collision filter */
    case 0x00100078: return (void *)s_rc;     /* test_rc: shape castRay */
    case 0x001F3360: ++*(native_ ? &ool_flt : &tr_flt); return (void *)func_001F3360;   /* test_rc: CCollisionFilter thunk (translated) */
    case 0x00100084: return (void *)s_swc;    /* test_sw3: ray collector */
    case 0x00100068: return (void *)s_wrc;    /* test_sw3, whole ray: shape castRay */
    case 0x0010006C: return (void *)s_wrf;    /* test_sw3, whole ray: another collision filter */
    case 0x00611EC0: return native_ ? (void *)__wrap_func_00611EC0 : (void *)func_00611EC0;
    case 0x00587280: return native_ ? (void *)__wrap_func_00587280 : (void *)func_00587280;
    case 0x00100088: return (void *)s_sal;    /* test_sw3: frame allocator push */
    case 0x0010008C: return (void *)s_sfr;    /* test_sw3: frame allocator block pop */
    case 0x00100090: return (void *)s_gcs;    /* test_ray: container getChildShape */
    case 0x00100094: return (void *)s_flt;    /* test_ray: shape-key filter */
    case 0x00100098: return (void *)s_sray;   /* test_ray: shape castRay (hit output) */
    case 0x0010009C: return (void *)s_scol;   /* test_ray: shape castRay (collector) */
    case 0x001000A0: return (void *)s_cba;   /* test_cab */
    case 0x001000A4: return (void *)s_cbf;   /* test_cab */
    case 0x001000A8: return (void *)s_cbcont;   /* test_cab */
    case 0x001000AC: return (void *)s_cbaabb;   /* test_cab */
    case 0x001000B0: return (void *)s_cbfirst;   /* test_cab */
    case 0x001000B4: return (void *)s_cbnext;   /* test_cab */
    case 0x001000B8: return (void *)s_cbchild;   /* test_cab */
    case 0x001000BC: return (void *)s_cbvalid;   /* test_cab */
    case 0x001000C0: return (void *)s_bubp;   /* test_bpu: broadphase +0x34 */
    case 0x001000C4: return (void *)s_bualloc;   /* test_bpu: stack allocator +0x1C */
    case 0x001000C8: return (void *)s_bufree;   /* test_bpu: stack allocator +0x20 */
    case 0x001000CC: return (void *)s_butask;   /* test_bpu: task +0x68 */
    }
    printf("resolve: bad address %08x\n", addr); exit(2);
}
typedef struct { volatile u32 key; void *volatile fn; } dc_ic_t;
extern "C" { dc_ic_t dc_rmemo[1024]; }   /* resolve memo (empty: every probe misses into the recording mips_resolve) */
extern "C" {
void *mips_resolve(u32 addr) {   /* the native walk answers these two itself */
    if (!noresolve_ && addr != 0x001F7B00u && addr != 0x000D51A0u && addr != LK(func_001F7B00) && addr != LK(func_000D51A0)) { T(0x5E50 << 16); T(addr); }
    return resolve(addr);
}
void *mips_resolve_w(u32 addr, u32 h1, u32 h2, u32 h3) { if (!noresolve_) { T(0x5E57 << 16); T(addr); T(h1); T(h2); T(h3); } return resolve(addr); }
void *dc_ic_miss(dc_ic_t *, u32 addr) { return mips_resolve(addr); }
void *dc_ic_miss_w(dc_ic_t *, u32 addr, u32 h1, u32 h2, u32 h3) { return mips_resolve_w(addr, h1, h2, h3); }
u32 TMainTask_Construct(u32 a0) { T(0x7A57 << 16); T(a0); M16(a0 + 0x20) = 0; return a0; }
u32 func_00539F80(u32 a0, u32 a1, u32 a2) { T(0x539F << 16); T(a0); T(a2); (void)a1; return 0; }
u32 func_000E4CE0(void) { return 0; }
}
static u32 node_new(u32 parent, u32 kind) {
    u32 n = heap_top; heap_top += 0xC0;
    memset((void *)(uintptr_t)n, 0, 0xC0);
    M32(n + 0x1C) = VTB + (kind & 7) * 0x40;
    M16(n + 4) = 0; M32(n + 0x24) = parent;
    if (parent) {   /* append at the tail of the child list */
        u32 *pp = (u32 *)(uintptr_t)(parent + 0x14);
        while (*pp) pp = (u32 *)(uintptr_t)(*pp + 0xC);
        *pp = n;
    }
    return n;
}
#define SWIN (VTB + 0x300u)   /* 16 input bytes */
static void build(u32 parent, int depth, u32 r) {
    int nk = (int)(hsh(r, 77) % (depth ? 5 : 7));
    for (int i = 0; i < nk; i++) {
        u32 h = hsh(r, i + 1000), n = node_new(parent, h);
        static const uint16_t fl[] = { 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0, 0x81, 0x82, 0x90, 0xB0, 0x83, 0x8080, 0x80A0,
                                       0x84, 0x22, 0x10, 0x01, 0x02, 0x0, 0x80, 0x80 };
        M16(n + 4) = fl[h % (sizeof fl / sizeof fl[0])];
        if (no2) M16(n + 4) &= ~2;
        if ((h >> 4 & 7) == 0) M16(n + 4) |= 0x8000;
        M16(n + 0x1A) = (h >> 8 & 3) == 0 ? (uint16_t)(1u << (h >> 10 & 3)) : 0;
        /* switch state of func_001F7B00 (kinds 0-2): enable, current, previous byte, two input bytes */
        static const int8_t sv[4] = { 0, 1, 2, -1 };
        const u32 g = hsh(h, 5);
        *(volatile int8_t *)(uintptr_t)(n + 0xB4) = (g & 3) ? 1 : 0; *(volatile int8_t *)(uintptr_t)(n + 0xB5) = g >> 2 & 7 ? g >> 5 & 1 : sv[g >> 5 & 3];
        *(volatile int8_t *)(uintptr_t)(n + 0xB6) = sv[g >> 7 & 3];
        M32(n + 0xAC) = SWIN + (g >> 9 & 15); M32(n + 0xB0) = SWIN + (g >> 13 & 15);
        if (depth < 4) build(n, depth + 1, h);
    }
}
/* compared / restored memory: the globals + vtables page range and the used node heap */
#define GLO 0x00872000u
#define GSZ 0x0000F000u
static u8 snapG[GSZ], snapH[0x100000], memG[GSZ], memH[0x100000];
static void save(u8 *g, u8 *h, u32 htop) { memcpy(g, (void *)(uintptr_t)GLO, GSZ); memcpy(h, (void *)(uintptr_t)HEAP, htop - HEAP); }
static void load(const u8 *g, const u8 *h, u32 htop) { memcpy((void *)(uintptr_t)GLO, g, GSZ); memcpy((void *)(uintptr_t)HEAP, h, htop - HEAP); }
static u32 trA[1 << 20], ntrA;
int map_window(void) {   /* before test_task / test_ktable / test_sap */
    if (mmap((void *)(uintptr_t)WLO, WSZ, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS | MAP_FIXED_NOREPLACE, -1, 0) != (void *)(uintptr_t)WLO) {
        printf("test_gamefast: cannot map the PS2 window at %08x\n", WLO); return 1;
    }
    return 0;
}
int test_task(void) {
    for (u32 k = 0; k < 8; k++) for (u32 s = 8; s <= 0x1C; s += 4) M32(VTB + k * 0x40 + s) = 0x00100000u | s;
    long bad = 0, runs = 0, calls = 0, oy = 0, os = 0;
    tr_yes = tr_sw = 0;
    for (u32 seed = 1; seed <= 4000; seed++) {
        ool_yes = ool_sw = 0;
        memset((void *)(uintptr_t)GLO, 0, GSZ); memset((void *)(uintptr_t)HEAP, 0, 0x100000);
        for (u32 k = 0; k < 8; k++) for (u32 s = 8; s <= 0x1C; s += 4) M32(VTB + k * 0x40 + s) = 0x00100000u | s;
        for (u32 k = 0; k < 3; k++) M32(VTB + k * 0x40 + 0x64) = 0x00100064u;
        for (u32 k = 0; k < 3; k++) M32(VTB + k * 0x40 + 0x1C) = seed & 3 ? LK(func_001F7B00) : 0x001F7B00u;
        M32(VTB + 3 * 0x40 + 0x1C) = seed & 3 ? LK(func_000D51A0) : 0x000D51A0u;
        no2 = (seed >> 2) & 1;
        seedv = seed * 0x9E3779B97F4A7C15ull;
        for (u32 k = 0; k < 16; k += 4) M32(SWIN + k) = 0x01020001u >> (hsh(seed, 40 + k) & 24);
        heap_top = HEAP;
        M32(TASK_MAIN) = seed % 50 == 0 ? 0 : MAINT;   /* 1 run in 50: first-call lazy main-task path */
        M32(TASK_DEPTH) = seed & 3;
        M16(MAINT + 0x20) = (seed % 3 == 0) ? (uint16_t)(1u << (seed >> 2 & 3)) : 0;
        u32 root = node_new(0, 0);
        build(root, 0, seed);
        const u32 a1 = (seed & 1) ? 0x80001234u : 0x00005678u;   /* caller registers flow into the calls */
        const f32 dt = 1.0f / 60.0f * (float)(seed % 4 + 1);
        u32 hsave = heap_top;
        save(snapG, snapH, hsave);
        u32 rv[2];
        for (int v = 0; v < 2; v++) {
            if (v) memset((void *)(uintptr_t)HEAP, 0, 0x100000);
            load(snapG, snapH, hsave); heap_top = hsave; ntr = 0; ncall = 0; h_sp = 0;
            native_ = v && M32(TASK_MAIN);   /* the first-call path is the translated original */
            rv[v] = (v ? __wrap_func_000E48A0 : func_000E48A0)(root, a1, 0x11112222u, 0xA3A3A3A3u, 0x7, 0x8, 0x9, 0xA, dt,
                                                                1.5f, -2.5f, 3.25f, 0.0f, -0.0f, 7.0f, 8.0f);
            if (!v) { save(memG, memH, 0x01100000u); memcpy(trA, tr, ntr * 4); ntrA = ntr; }
        }
        native_ = 0; if (no2) { oy += ool_yes; os += ool_sw; }
        runs++; calls += ncall;
        int same_tr = ntrA == ntr && !memcmp(trA, tr, ntr * 4), same_mem = !memcmp(memG, (void *)(uintptr_t)GLO, GSZ) && !memcmp(memH, (void *)(uintptr_t)HEAP, 0x100000);
        if ((!same_tr || !same_mem || rv[0] != rv[1]) && bad++ < 6) {
            u32 i = 0; while (i < ntr && i < ntrA && tr[i] == trA[i]) i++;
            printf("E48A0 MISMATCH seed %u: trace %s (len %u/%u, first diff word %u: %08x/%08x) mem %s v0 %08x/%08x\n", seed,
                   same_tr ? "same" : "DIFF", ntrA, ntr, i, i < ntrA ? trA[i] : 0, i < ntr ? tr[i] : 0, same_mem ? "same" : "DIFF", rv[0], rv[1]);
        }
    }
    no2 = 0;
    printf("func_000E48A0: %ld walks (%ld virtual calls), %ld mismatches; may-update calls of the original %ld + %ld, native out of line that had to be in place %ld + %ld\n",
           runs, calls, bad, tr_yes, tr_sw, oy, os);
    return bad != 0 || oy || os || tr_yes < 1000 || tr_sw < 1000;
}

/* ---- func_001FF1D0 (KeyTable pair test) and func_001EF830 (pair filter): translated originals (FF6F0 index check,
 * FF5E0 bitset AND, FF6B0 any) vs native on random tables, every in-range pair, out-of-range indices (error path;
 * run after test_task, which maps the window) ---- */
extern "C" {
extern int h_trap;
u32 func_001FF1D0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 func_001EF830(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 __wrap_func_001FF1D0(u32 a, u32 b);
u32 __wrap_func_001EF830(u32 self, u32 a, u32 b);
u32 func_001F3260(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 __wrap_func_001F3260(u32 out, u32 self, u32 a, u32 b);
u32 __real_func_001FF1D0(u32 a, u32 b) { return func_001FF1D0(a, b, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); }
}
#define KT_TABLE 0x00872F90u
#define KT_OBJ 0x00873000u    /* {?, n, data} */
#define KT_DATA 0x00900000u
int test_ktable(void) {
    long bad = 0, n_ = 0;
    M32(0x0077F760) = 0x0077F800;   /* error path: the stderr FILE pointer word func_001FF6F0 reads */
    for (u32 seed = 1; seed <= 400; seed++) {
        seedv = seed * 0x2545F4914F6CDD1Dull;
        const u32 n = 1 + hsh(seed, 1) % 64;
        M32(KT_TABLE) = KT_OBJ; M32(KT_OBJ + 4) = n; M32(KT_OBJ + 8) = KT_DATA;
        for (u32 i = 0; i < (n + 4) * 8; i++) {   /* dense or sparse masks (a bit in 1 word of 8), past n too */
            const u32 h = hsh(seed, 100 + i);
            M32(KT_DATA + 4 * i) = (seed & 1) ? h : ((h & 7) == 0 ? 1u << (h >> 27) : 0);
        }
        for (u32 a = 0; a < n + 2; a++)
            for (u32 b = 0; b < n + 2; b++) {
                const u32 aa = a == n + 1 ? 0xFFFFFFFFu : a, bb = b == n + 1 ? 0x80000000u : b;
                h_sp = 0;
                const int t0 = h_trap;
                const u32 r0 = func_001FF1D0(aa, bb, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                const int t1 = h_trap;
                const u32 r1 = __wrap_func_001FF1D0(aa, bb);
                const int t2 = h_trap;
                const u32 e0 = func_001EF830(0x1234u, aa, bb, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                const int t3 = h_trap;
                const u32 e1 = __wrap_func_001EF830(0x1234u, aa, bb);
                const int t4 = h_trap;
                n_ += 2;
                /* the collidable filter's virtual around it: result byte (its neighbours kept) and v0 */
                M32(0x00873124u) = aa; M32(0x0087315Cu) = bb;
                M32(0x00873180u) = 0xA5A5A5A5u; const u32 f0 = func_001F3260(0x00873181u, 0x1234u, 0x00873100u, 0x00873140u, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0), m0 = M32(0x00873180u);
                M32(0x00873180u) = 0xA5A5A5A5u; const u32 f1 = __wrap_func_001F3260(0x00873181u, 0x1234u, 0x00873100u, 0x00873140u), m1 = M32(0x00873180u);
                if ((f0 != f1 || m0 != m1) && bad++ < 6) printf("1F3260 MISMATCH seed %u a %08x b %08x: %u/%u %08x/%08x\n", seed, aa, bb, f0, f1, m0, m1);
                if ((r0 != r1 || e0 != e1 || t1 - t0 != t2 - t1 || t3 - t2 != t4 - t3) && bad++ < 6)
                    printf("1FF1D0/1EF830 MISMATCH seed %u a %08x b %08x: pair %u/%u filter %u/%u traps %d/%d %d/%d\n", seed,
                           aa, bb, r0, r1, e0, e1, t1 - t0, t2 - t1, t3 - t2, t4 - t3);
            }
    }
    printf("func_001FF1D0 / func_001EF830: %ld checks, %ld mismatches\n", n_, bad);
    return bad != 0;
}

/* ---- func_0060C890 (endpoint pair insert) and func_0060CB60 (record index fix-up): translated originals vs native on
 * random sorted endpoint lists with sentinels (key 0 first, 0xFFFF last), lists at capacity (the grow stub
 * func_005483E0 records its arguments and moves the data to a new block), random record arrays / bounds ---- */
extern "C" {
u32 func_0060C890(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 func_0060CB60(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 __wrap_func_0060C890(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 __wrap_func_0060CB60(u32 a0, u32 a1, u32 a2, u32 a3);
static u32 grow_top;
u32 func_005483E0(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32, f32, f32, f32, f32, f32, f32) {
    T(0x6E0 << 16); T(a0); T(a1); T(a2); T(a3); T(t0); T(t1); T(t2); T(t3); T(fbits(f12));
    const u32 nd = grow_top; grow_top += a1 * a2 + 16;
    memcpy((void *)(uintptr_t)nd, (void *)(uintptr_t)M32(a0), (M32(a0 + 8) & 0x3FFFFFFFu) * 4);
    M32(a0) = nd; M32(a0 + 8) = (M32(a0 + 8) & 0xC0000000u) | a1;
    return nd ^ 0x5A5A;
}
}
#define SAP_LIST 0x00874000u
#define SAP_OUT 0x00874100u
#define SAP_DATA 0x00A00000u   /* .. 0x00A80000 list data, grown blocks after it */
#define SAP_REC 0x00B00000u
#define SAP_RSZ 0x00010000u
#define SAP_LSZ 0x00100000u
static u8 sapA[SAP_LSZ], sapS[SAP_LSZ], recA[SAP_RSZ], recS[SAP_RSZ];
int test_sap(void) {
    long bad = 0, n_ = 0;
    for (u32 seed = 1; seed <= 20000; seed++) {
        seedv = seed * 0xD1B54A32D192ED03ull;
        /* list: n entries, keys sorted in [1, 0xFFFE] between sentinels 0 / 0xFFFF; capacity n (grow) or more */
        const u32 n = 2 + hsh(seed, 1) % 300, cap = (hsh(seed, 2) & 3) ? n + 2 + hsh(seed, 3) % 8 : n + (hsh(seed, 3) & 1);
        memset((void *)(uintptr_t)SAP_DATA, 0, SAP_LSZ);
        M32(SAP_LIST) = SAP_DATA; M32(SAP_LIST + 4) = n; M32(SAP_LIST + 8) = cap | (hsh(seed, 4) & 0xC0000000u);
        const u32 span = 1 + hsh(seed, 5) % 0xFFFD;
        u32 k = 0;
        for (u32 i = 0; i < n; i++) {
            if (i == 0) k = 0; else if (i == n - 1) k = 0xFFFF;
            else { k += hsh(seed, 10 + i) % (2 * span / n + 1); if (k > 0xFFFE) k = 0xFFFE; if (k < 1) k = 1; }
            M16(SAP_DATA + 4 * i) = (uint16_t)k; M16(SAP_DATA + 4 * i + 2) = (uint16_t)hsh(seed, 5000 + i);
        }
        u32 lo = 1 + hsh(seed, 6) % 0xFFFE, hi = 1 + hsh(seed, 7) % 0xFFFE;
        if (lo > hi) { u32 t = lo; lo = hi; hi = t; }
        if (hsh(seed, 8) % 5 == 0) { const u32 j = 1 + hsh(seed, 9) % (n - 1); lo = hi = M16(SAP_DATA + 4 * (j < n - 1 ? j : 1)); }
        if (lo == 0) lo = hi = 1;
        const u32 id = hsh(seed, 11) & 0xFFFF, a3 = lo | (hsh(seed, 12) & 0xFFFF0000u), t0 = hi | (hsh(seed, 13) & 0xFFFF0000u);
        M32(SAP_OUT) = 0xEEEEEEEEu;
        memcpy(sapS, (void *)(uintptr_t)SAP_DATA, SAP_LSZ);
        const u32 l0 = M32(SAP_LIST), l1 = M32(SAP_LIST + 4), l2 = M32(SAP_LIST + 8);
        u32 rv[2], lst[2][3], outv[2];
        for (int v = 0; v < 2; v++) {
            memcpy((void *)(uintptr_t)SAP_DATA, sapS, SAP_LSZ);
            M32(SAP_LIST) = l0; M32(SAP_LIST + 4) = l1; M32(SAP_LIST + 8) = l2; M32(SAP_OUT) = 0xEEEEEEEEu;
            grow_top = SAP_DATA + 0x80000; ntr = 0; h_sp = 0;
            rv[v] = (v ? __wrap_func_0060C890 : func_0060C890)(SAP_LIST, 0x77u, id | (hsh(seed, 14) & 0xFFFF0000u), a3, t0,
                                                               SAP_OUT, SAP_OUT + 2, 0x99u, 0.5f, 1.5f, 2.5f, 3.5f, 4.5f, 5.5f, 6.5f, 7.5f);
            lst[v][0] = M32(SAP_LIST); lst[v][1] = M32(SAP_LIST + 4); lst[v][2] = M32(SAP_LIST + 8); outv[v] = M32(SAP_OUT);
            if (!v) { memcpy(sapA, (void *)(uintptr_t)SAP_DATA, SAP_LSZ); memcpy(trA, tr, ntr * 4); ntrA = ntr; }
        }
        n_++;
        if ((rv[0] != rv[1] || memcmp(lst[0], lst[1], 12) || outv[0] != outv[1] || memcmp(sapA, (void *)(uintptr_t)SAP_DATA, SAP_LSZ) ||
             ntrA != ntr || memcmp(trA, tr, ntr * 4)) && bad++ < 6)
            printf("60C890 MISMATCH seed %u: v0 %08x/%08x out %08x/%08x n %u/%u\n", seed, rv[0], rv[1], outv[0], outv[1], lst[0][1], lst[1][1]);
        /* records: random u16 indices, random bounds (0 and 1 included: wrap to 0xFFFF / 0xFFFE) */
        const u32 cnt = hsh(seed, 20) % 200;
        for (u32 i = 0; i < SAP_RSZ / 4; i++) M32(SAP_REC + 4 * i) = hsh(seed, 30 + i) % 5 == 0 ? hsh(seed, 90000 + i) : (hsh(seed, 30 + i) & 0x01FF01FFu);
        for (u32 i = 0; i < 6; i++) { const u32 h = hsh(seed, 40 + i); M16(SAP_OUT + 0x10 + 2 * i) = (uint16_t)((h & 3) == 0 ? (h >> 8) % 3 : (h >> 8) % 0x220); }
        memcpy(recS, (void *)(uintptr_t)SAP_REC, SAP_RSZ);
        u32 rr[2];
        for (int v = 0; v < 2; v++) {
            memcpy((void *)(uintptr_t)SAP_REC, recS, SAP_RSZ); h_sp = 0;
            rr[v] = v ? __wrap_func_0060CB60(0x55u, SAP_REC + 16, cnt, SAP_OUT + 0x10)
                      : func_0060CB60(0x55u, SAP_REC + 16, cnt, SAP_OUT + 0x10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            if (!v) memcpy(recA, (void *)(uintptr_t)SAP_REC, SAP_RSZ);
        }
        n_++;
        if ((rr[0] != rr[1] || memcmp(recA, (void *)(uintptr_t)SAP_REC, SAP_RSZ)) && bad++ < 6)
            printf("60CB60 MISMATCH seed %u count %u\n", seed, cnt);
    }
    printf("func_0060C890 / func_0060CB60: %ld cases, %ld mismatches\n", n_, bad);
    return bad != 0;
}

/* ---- func_0060A860 (broadphase update of moved handles): translated original vs native from identical consistent
 * sweep-and-prune states (N handles, 3 sorted edge lists between sentinels, handle edge indices matching), random
 * moves (jitter, jumps, ties in a narrow key range, inverted min > max, repeated ids); the four pair callees are
 * recording stubs (the arguments they read). Compared: handles + lists + bounds memory, call trace, v0 ---- */
extern "C" {
u32 func_0060A860(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 __wrap_func_0060A860(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
static u32 pcall(u32 tag, u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, int five) {
    T(tag); T(a0); T(a1); T(a2); if (five) { T(a3); T(t0); }
    return hsh(++ncall, tag ^ a1);
}
u32 func_006090A0(u32 a0, u32 a1, u32 a2, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) { return pcall(0xA0A0, a0, a1, a2, 0, 0, 0); }
u32 func_00609120(u32 a0, u32 a1, u32 a2, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) { return pcall(0x9120, a0, a1, a2, 0, 0, 0); }
u32 func_006091A0(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) { return pcall(0x91A0, a0, a1, a2, a3, t0, 1); }
u32 func_00609290(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) { return pcall(0x9290, a0, a1, a2, a3, t0, 1); }
}
#define SU_OBJ 0x00C00000u
#define SU_H 0x00C01000u      /* handles, 16 B */
#define SU_L 0x00C10000u      /* list data, 0x10000 per axis */
#define SU_B 0x00C40000u      /* bounds records, 32 B */
#define SU_ID 0x00C48000u
#define SU_LO 0x00C00000u
#define SU_SZ 0x00050000u
static u8 suS[SU_SZ], suA[SU_SZ];
static void su_build(u32 seed, u32 nh, u32 span) {
    memset((void *)(uintptr_t)SU_LO, 0, SU_SZ);
    M32(SU_OBJ + 0xA0) = SU_H; M32(SU_OBJ + 0xD8) = 0x00876540u;
    static const u32 fmi[3] = {8, 0, 2}, fma[3] = {0xA, 4, 6};
    for (u32 ax = 0; ax < 3; ax++) {
        static u32 key[2048], ord[2048];
        const u32 n = 2 * nh + 2, L = SU_OBJ + 0xAC + 12 * ax, d = SU_L + 0x10000 * ax;
        M32(L) = d; M32(L + 4) = n; M32(L + 8) = n + 8;
        for (u32 i = 1; i <= nh; i++) {
            u32 a = 2 + hsh(seed, 1000 * ax + 2 * i) % span, b = 2 + hsh(seed, 1000 * ax + 2 * i + 1) % span;
            if (a > b) { u32 t = a; a = b; b = t; }
            key[2 * i] = a & ~1u; key[2 * i + 1] = b | 1u;
        }
        u32 m = 0;
        for (u32 e = 2; e < n; e++) ord[m++] = e;   /* edge e: handle e >> 1, max if e & 1 */
        for (u32 i = 1; i < m; i++)   /* insertion sort by key, ties in random-ish order */
            for (u32 j = i; j > 0 && (key[ord[j - 1]] > key[ord[j]] ||
                                      (key[ord[j - 1]] == key[ord[j]] && (hsh(seed, ord[j] * 7 + ax) & 1))); j--) {
                u32 t = ord[j]; ord[j] = ord[j - 1]; ord[j - 1] = t;
            }
        M16(d) = 0; M16(d + 2) = 0; M16(d + 4 * (n - 1)) = 0xFFFF; M16(d + 4 * (n - 1) + 2) = 0;
        M16(SU_H + fmi[ax]) = 0; M16(SU_H + fma[ax]) = (uint16_t)(n - 1);
        for (u32 s = 0; s < m; s++) {
            const u32 e = ord[s], hid = e >> 1;
            M16(d + 4 * (s + 1)) = (uint16_t)key[e]; M16(d + 4 * (s + 1) + 2) = (uint16_t)hid;
            M16(SU_H + 16 * hid + ((e & 1) ? fma[ax] : fmi[ax])) = (uint16_t)(s + 1);
        }
    }
    for (u32 i = 0; i <= nh; i++) M32(SU_H + 16 * i + 0xC) = hsh(seed, 77777 + i);
}
int test_sapu(void) {
    long bad = 0, n_ = 0, calls = 0;
    for (u32 seed = 1; seed <= 6000; seed++) {
        seedv = seed * 0x9E3779B97F4A7C15ull;
        const u32 nh = 1 + hsh(seed, 1) % 300;
        const u32 spans[4] = {40, 700, 0x2000, 0xFFF8};
        const u32 span = spans[hsh(seed, 2) & 3];
        su_build(seed, nh, span);
        const u32 cnt = hsh(seed, 3) % 24, mode = hsh(seed, 4);
        for (u32 i = 0; i < cnt; i++) {
            const u32 id = 1 + hsh(seed, 100 + i) % nh;
            M32(SU_ID + 4 * i) = SU_ID + 0x400 + 16 * i; M32(SU_ID + 0x400 + 16 * i) = id;   /* entry -> object, first word = id */
            for (u32 ax = 0; ax < 3; ax++) {
                const u32 fmi = ax == 0 ? 8 : ax == 1 ? 0 : 2, fma = ax == 0 ? 0xA : ax == 1 ? 4 : 6, d = SU_L + 0x10000 * ax;
                const u32 omin = M16(d + 4 * M16(SU_H + 16 * id + fmi)), omax = M16(d + 4 * M16(SU_H + 16 * id + fma));
                u32 h1 = hsh(seed, 200 + 8 * i + ax), lo, hi;
                switch ((mode >> (2 * (i & 3))) & 3) {
                case 0: lo = omin + (h1 % 9) - 4; hi = omax + ((h1 >> 8) % 9) - 4; break;           /* jitter */
                case 1: lo = 2 + h1 % span; hi = lo + (h1 >> 16) % 64; break;                         /* jump */
                case 2: { int dlt = (int)(h1 % 41) - 20; lo = omin + dlt; hi = omax + dlt; break; }   /* translate */
                default: lo = 2 + h1 % span; hi = 2 + (h1 >> 12) % span; break;                       /* may invert */
                }
                if ((int)lo < 2) lo = 2; if ((int)hi < 2) hi = 2; if (lo > 0xFFFC) lo = 0xFFFC; if (hi > 0xFFFC) hi = 0xFFFC;
                M32(SU_B + 32 * i + 4 * ax) = lo << 15 | (hsh(seed, 300 + i * 8 + ax) & 0x7FFF);
                M32(SU_B + 32 * i + 0x10 + 4 * ax) = hi << 15 | (hsh(seed, 400 + i * 8 + ax) & 0x7FFF);
            }
        }
        memcpy(suS, (void *)(uintptr_t)SU_LO, SU_SZ);
        u32 rv[2];
        for (int v = 0; v < 2; v++) {
            memcpy((void *)(uintptr_t)SU_LO, suS, SU_SZ);
            ntr = 0; ncall = 0; h_sp = 0;
            rv[v] = (v ? __wrap_func_0060A860 : func_0060A860)(SU_OBJ, SU_ID, SU_B, cnt, 0x00877700u, 0x00877800u, 0x1111u, 0x2222u,
                                                              0, 0, 0, 0, 0, 0, 0, 0);
            if (!v) { memcpy(suA, (void *)(uintptr_t)SU_LO, SU_SZ); memcpy(trA, tr, ntr * 4); ntrA = ntr; }
        }
        n_++; calls += ncall;
        if ((rv[0] != rv[1] || memcmp(suA, (void *)(uintptr_t)SU_LO, SU_SZ) || ntrA != ntr || memcmp(trA, tr, ntr * 4)) && bad++ < 6) {
            u32 off = 0; while (off < SU_SZ && suA[off] == ((u8 *)(uintptr_t)SU_LO)[off]) off++;
            printf("60A860 MISMATCH seed %u (n %u span %u count %u): v0 %08x/%08x trace %u/%u, first byte diff at %08x\n", seed, nh,
                   span, cnt, rv[0], rv[1], ntrA, ntr, SU_LO + off);
        }
    }
    printf("func_0060A860: %ld updates (%ld pair calls), %ld mismatches\n", n_, calls, bad);
    return bad != 0;
}

/* ---- func_006093C0 (the same update from float AABBs): as above, the moves given as floats through random offsets /
 * scales (keys land on, between and outside 0..65532; negative, huge, Inf and NaN bounds; inverted boxes). The
 * quantisation constants D_007792A0 / D_0081CB90 / D_00826ED0 are the game's (written here as in SLUS data) ---- */
extern "C" {
u32 func_006093C0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 __wrap_func_006093C0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
}
int test_sapf(void) {
    long bad = 0, n_ = 0, calls = 0, odd = 0;
    for (u32 seed = 1; seed <= 6000; seed++) {
        seedv = seed * 0x9E3779B97F4A7C15ull + 0x5AF;
        for (u32 k = 0; k < 4; k++) { MF(0x007792A0u + 4 * k) = 65532.0f; MF(0x0081CB90u + 4 * k) = 0.0f; MF(0x00826ED0u + 4 * k) = 65536.0f; }
        const u32 nh = 1 + hsh(seed, 1) % 300;
        const u32 spans[4] = {40, 700, 0x2000, 0xFFF8};
        const u32 span = spans[hsh(seed, 2) & 3];
        su_build(seed, nh, span);
        float off[8], sc[4];
        for (u32 k = 0; k < 8; k++) { off[k] = (hsh(seed, 50 + k) & 1) ? (float)((int)(hsh(seed, 60 + k) % 4001) - 2000) * 0.25f : 0.0f; MF(SU_OBJ + 0x40 + 4 * k) = off[k]; }
        for (u32 k = 0; k < 4; k++) { sc[k] = (hsh(seed, 70 + k) & 1) ? 0.125f + (float)(hsh(seed, 80 + k) % 1000) * 0.01f : 1.0f; MF(SU_OBJ + 0x60 + 4 * k) = sc[k]; }
        const u32 cnt = hsh(seed, 3) % 24, mode = hsh(seed, 4);
        for (u32 i = 0; i < cnt; i++) {
            const u32 id = 1 + hsh(seed, 100 + i) % nh;
            M32(SU_ID + 4 * i) = SU_ID + 0x400 + 16 * i; M32(SU_ID + 0x400 + 16 * i) = id;
            for (u32 ax = 0; ax < 4; ax++) {
                u32 lo = 2 + hsh(seed, 900 + i) % span, hi = lo + 3;
                u32 h1 = hsh(seed, 200 + 8 * i + ax);
                if (ax < 3) {
                    const u32 fmi = ax == 0 ? 8 : ax == 1 ? 0 : 2, fma = ax == 0 ? 0xA : ax == 1 ? 4 : 6, d = SU_L + 0x10000 * ax;
                    const u32 omin = M16(d + 4 * M16(SU_H + 16 * id + fmi)), omax = M16(d + 4 * M16(SU_H + 16 * id + fma));
                    switch ((mode >> (2 * (i & 3))) & 3) {
                    case 0: lo = omin + (h1 % 9) - 4; hi = omax + ((h1 >> 8) % 9) - 4; break;
                    case 1: lo = 2 + h1 % span; hi = lo + (h1 >> 16) % 64; break;
                    case 2: { int dlt = (int)(h1 % 41) - 20; lo = omin + dlt; hi = omax + dlt; break; }
                    default: lo = 2 + h1 % span; hi = 2 + (h1 >> 12) % span; break;
                    }
                    if ((int)lo < 2) lo = 2; if ((int)hi < 2) hi = 2; if (lo > 0xFFFC) lo = 0xFFFC; if (hi > 0xFFFC) hi = 0xFFFC;
                }
                /* the float that quantises to about that key (+ a fraction); the keys both versions derive are what count */
                float fl = ((float)lo + (float)(hsh(seed, 300 + i * 8 + ax) & 0xFF) / 256.0f) / sc[ax] - off[ax];
                float fh = ((float)hi + (float)(hsh(seed, 400 + i * 8 + ax) & 0xFF) / 256.0f) / sc[ax] - off[4 + ax];
                const u32 o = hsh(seed, 500 + i * 8 + ax) % 400;   /* out-of-range and non-finite bounds: clamp paths */
                if (o < 12) { static const u32 w[6] = { 0x7FC00000u, 0x7F800000u, 0xFF800000u, 0xC9000000u, 0x4B000000u, 0x80000000u };
                    union { u32 u; float f; } q; q.u = w[o % 6]; if (o < 6) fl = q.f; else fh = q.f; odd++; }
                MF(SU_B + 32 * i + 4 * ax) = fl; MF(SU_B + 32 * i + 0x10 + 4 * ax) = fh;
            }
        }
        memcpy(suS, (void *)(uintptr_t)SU_LO, SU_SZ);
        u32 rv[2];
        for (int v = 0; v < 2; v++) {
            memcpy((void *)(uintptr_t)SU_LO, suS, SU_SZ);
            ntr = 0; ncall = 0; h_sp = 0;
            rv[v] = (v ? __wrap_func_006093C0 : func_006093C0)(SU_OBJ, SU_ID, SU_B, cnt, 0x00877700u, 0x00877800u, 0x1111u, 0x2222u,
                                                              0, 0, 0, 0, 0, 0, 0, 0);
            if (!v) { memcpy(suA, (void *)(uintptr_t)SU_LO, SU_SZ); memcpy(trA, tr, ntr * 4); ntrA = ntr; }
        }
        n_++; calls += ncall;
        /* v0: the original returns the last pair callee's result, or what the caller left in v0 when none ran */
        if ((rv[0] != rv[1] || memcmp(suA, (void *)(uintptr_t)SU_LO, SU_SZ) || ntrA != ntr || memcmp(trA, tr, ntr * 4)) && bad++ < 6) {
            u32 off2 = 0; while (off2 < SU_SZ && suA[off2] == ((u8 *)(uintptr_t)SU_LO)[off2]) off2++;
            printf("6093C0 MISMATCH seed %u (n %u span %u count %u): v0 %08x/%08x trace %u/%u, first byte diff at %08x\n", seed, nh,
                   span, cnt, rv[0], rv[1], ntrA, ntr, SU_LO + off2);
        }
    }
    printf("func_006093C0: %ld updates (%ld pair calls, %ld out-of-range / non-finite bounds), %ld mismatches\n", n_, calls, odd, bad);
    return bad != 0 || calls < 100000 || odd < 1000;
}

/* ---- func_00289BA0 / func_00289F10 (CSD cast tree draw walk): translated originals vs native on random node forests
 * (first child / next sibling, optional src3 / src4, flag words from the bits the walk tests, +0x40 floats incl. -0 and
 * NaN, anim +8 zero or not), random flags / depth stack arguments; the callees are recording stubs (the arguments their
 * masks read) whose scripted effects on node / parent flags and +0x28 / +0x40 / +0x44 are a pure function of the
 * call's position and arguments. Compared: the whole CSD memory block, call trace, v0 ---- */
extern "C" {
u32 func_00289BA0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 __wrap_func_00289BA0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
extern volatile u32 dc_mips_argsp;
static const u32 cs_bits[] = {0x8000, 0x10000, 0x8000, 0x80000, 0x100000, 0x200000, 0xF00, 0x700, 0x18000, 0x40000, 0x100, 0x78000};
static u32 cs_rbits(u32 h) { u32 w = 0; for (int k = 0; k < 4; k++, h >>= 5) if (h & 1) w |= cs_bits[(h >> 1) % 12]; return w; }
static const u32 cs_fl[] = {0x00000000u, 0x80000000u, 0x3F800000u, 0x40200000u, 0x7FC00000u, 0x3F800001u};
static u32 cs_hit(u32 tag, u32 a0) { return hsh(++ncall, tag ^ a0); }
u32 func_0028E290(u32 a0, u32 a1, u32 a2, u32 a3, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {
    T(0xE290); T(a0); T(a1); T(a2); T(a3); const u32 h = cs_hit(0xE290, a0);
    if ((h & 3) == 0) M32(a0 + 0x7C) = cs_rbits(h >> 8);
    return h;
}
/* node stack push / pop (func_0028D560 / func_0028D5D0) and the vector insert func_000D71D0 run translated; its
 * allocator / free are recording stubs (bump allocation inside the compared block) */
static u32 cs_heap;
u32 func_000D6BD0(u32 a0, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {
    T(0xD6BD); T(a0); const u32 p = cs_heap; cs_heap += (a0 + 15) & ~15u; return p;
}
u32 func_000D6BF0(u32 a0, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) { T(0xD6BF); T(a0); return 0; }
u32 func_0028A0A0(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14, f32 f15, f32 f16,
                  f32 f17, f32 f18, f32 f19) {
    T(0xA0A0); T(a0); T(a1); T(a2); T(a3); T(t0); T(t1); T(t2); T(t3);
    T(fbits(f12)); T(fbits(f13)); T(fbits(f14)); T(fbits(f15)); T(fbits(f16)); T(fbits(f17)); T(fbits(f18)); T(fbits(f19));
    const u32 h = cs_hit(0xA0A0, a0);
    if (h & 1) M32(a0 + 0x28) += 1;
    if (h & 2) M32(a0 + 0x44) ^= 4;
    if (h & 4) M32(a0 + 0x40) = cs_fl[(h >> 8) % 6];
    if ((h & 0x18) == 0) M32(a0 + 0x7C) ^= cs_bits[(h >> 12) % 12];
    return h;
}
u32 func_0028ACE0(u32 a0, u32 a1, u32 a2, u32, u32, u32, u32, u32, f32, f32, f32 f14, f32 f15, f32 f16, f32 f17, f32 f18, f32 f19) {
    T(0xACE0); T(a0); T(a1); T(a2); T(fbits(f14)); T(fbits(f15)); T(fbits(f16)); T(fbits(f17)); T(fbits(f18)); T(fbits(f19));
    const u32 h = cs_hit(0xACE0, a0);
    if (h & 1) M32(a0 + 0x7C) ^= 0x8000;
    return h;
}
u32 func_0028A7D0(u32 a0, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {
    T(0xA7D0); T(a0); const u32 h = cs_hit(0xA7D0, a0);
    if ((h & 3) == 0) M32(a0 + 0x7C) ^= 0x8000;
    return h;
}
u32 func_0028A380(u32 a0, u32 a1, u32 a2, u32 a3, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {
    T(0xA380); T(a0); T(a1); T(a2); T(a3); const u32 h = cs_hit(0xA380, a0);
    if (a2 && (h & 3) == 0) M32(a2 + 0x7C) ^= 0x100000;
    if ((h & 0x1C) == 0) M32(a0 + 0x7C) ^= 0x100000;
    return h;
}
}
#define CS_LO 0x00D00000u
#define CS_SZ 0x00080000u
#define CS_CTX 0x00D00000u
#define CS_NODES 0x00D01000u
#define CS_S 0x00D20000u
#define CS_P4 0x00D20100u
#define CS_PC 0x00D21000u
#define CS_ANIM 0x00D30000u
#define CS_S3 0x00D40000u
#define CS_E8 0x00D40100u
#define CS_S4 0x00D50000u
#define CS_X4 0x00D50100u
#define CS_ARGS 0x00D7F000u
#define CS_VEC 0x00D60000u    /* node stack vector {cap, size, data}; data 0x00D60100, reallocations from 0x00D68000 */
#define CS_STKP 0x00873164u   /* gp-0x4E0C: the vector pointer; gp-0x4E08 / gp-0x4E04 after it */
static u8 csS[CS_SZ], csA[CS_SZ];
int test_csd(void) {
    long bad = 0, n_ = 0, calls = 0;
    for (u32 seed = 1; seed <= 6000; seed++) {
        seedv = seed * 0xA24BAED4963EE407ull;
        memset((void *)(uintptr_t)CS_LO, 0, CS_SZ);
        const u32 n = 1 + hsh(seed, 1) % 150;
        static int32_t par[256], first[256], last[256], next[256];
        for (u32 i = 0; i < n; i++) { first[i] = last[i] = next[i] = -1; par[i] = i && (hsh(seed, 10 + i) % 5) ? (int32_t)(hsh(seed, 20 + i) % i) : -1; }
        int32_t top_last = -1;
        for (u32 i = 0; i < n; i++) {
            if (par[i] < 0) { if (top_last >= 0) next[top_last] = (int32_t)i; top_last = (int32_t)i; }
            else { const u32 p = (u32)par[i]; if (last[p] >= 0) next[last[p]] = (int32_t)i; else first[p] = (int32_t)i; last[p] = (int32_t)i; }
        }
        M32(CS_CTX + 4) = CS_NODES; M32(CS_CTX + 8) = hsh(seed, 2);
        M32(CS_S + 4) = CS_P4; M32(CS_S + 0xC) = CS_PC; M32(CS_S3 + 4) = CS_E8; M32(CS_S4) = CS_X4;
        for (u32 k = 0; k < 8; k++) M32(CS_ANIM + 16 * k + 8) = (hsh(seed, 30 + k) & 3) ? hsh(seed, 40 + k) | 1 : 0;
        for (u32 i = 0; i < n; i++) {
            const u32 nd = CS_NODES + 0x144 * i, h = hsh(seed, 1000 + i);
            M32(nd + 0x7C) = cs_rbits(h); M32(nd + 0x8C) = (h >> 20) % 5 ? 0x00D00010u : 0;
            M32(nd + 0x28) = h & 3; M32(nd + 0x44) = (h >> 2) & 3; M32(nd + 0x40) = cs_fl[(h >> 4) % 6];
            M32(nd + 0x80) = hsh(seed, 2000 + i); M32(nd + 0x140) = hsh(seed, 3000 + i);
            M32(CS_P4 + 4 * i) = CS_ANIM + 16 * (hsh(seed, 4000 + i) % 8);
            M32(CS_PC + 8 * i) = (u32)first[i]; M32(CS_PC + 8 * i + 4) = (u32)next[i];
            M32(CS_E8 + 8 * i) = hsh(seed, 5000 + i); M32(CS_X4 + 4 * i) = hsh(seed, 6000 + i);
        }
        const u32 m = hsh(seed, 3);
        const u32 s3 = (m & 1) ? CS_S3 : 0, s4 = (m & 2) ? CS_S4 : 0, flags = (m >> 4) & 0xF, depth = (m >> 8) % 3 == 0 ? 0 : (m >> 10) % 3;
        const u32 parent = (m >> 12) % 3 == 0 && n > 1 ? CS_NODES + 0x144 * (n - 1) : 0;   /* a caller-supplied parent (also a node) */
        M32(CS_ARGS) = flags; M32(CS_ARGS + 4) = 0; M32(CS_ARGS + 8) = depth; M32(CS_ARGS + 12) = 0;
        {   /* node stack: size 1-8, capacity size (+ 0-5): the first pushes reallocate on some seeds */
            const u32 sz = 1 + (m >> 16) % 8, cap = sz + ((m >> 20) % 3 ? (m >> 22) % 6 : 0);
            M32(CS_VEC) = cap; M32(CS_VEC + 4) = sz; M32(CS_VEC + 8) = CS_VEC + 0x100;
            for (u32 k = 0; k < 64; k++) M32(CS_VEC + 0xFC + 4 * k) = hsh(seed, 7000 + k);
        }
        const f32 fa[8] = {1.5f, -2.0f, 3.25f, 0.0f, -0.0f, 7.0f, 8.5f, 9.0f};
        memcpy(csS, (void *)(uintptr_t)CS_LO, CS_SZ);
        u32 rv[2], gw[2][3];
        for (int v = 0; v < 2; v++) {
            memcpy((void *)(uintptr_t)CS_LO, csS, CS_SZ);
            M32(CS_STKP) = CS_VEC; M32(CS_STKP + 4) = 0xAAAA0000u; M32(CS_STKP + 8) = 0xBBBB0000u; cs_heap = 0x00D68000u;
            ntr = 0; ncall = 0; h_sp = 0; dc_mips_argsp = CS_ARGS;
            rv[v] = (v ? __wrap_func_00289BA0 : func_00289BA0)(CS_CTX, 0, CS_S, s3, s4, 0x5A5Au, parent, 0x7A7Au, fa[0], fa[1], fa[2], fa[3],
                                                              fa[4], fa[5], fa[6], fa[7]);
            for (int k = 0; k < 3; k++) gw[v][k] = M32(CS_STKP + 4 * k);
            if (!v) { memcpy(csA, (void *)(uintptr_t)CS_LO, CS_SZ); memcpy(trA, tr, ntr * 4); ntrA = ntr; }
        }
        n_++; calls += ncall;
        if ((rv[0] != rv[1] || memcmp(gw[0], gw[1], sizeof gw[0]) || memcmp(csA, (void *)(uintptr_t)CS_LO, CS_SZ) || ntrA != ntr || memcmp(trA, tr, ntr * 4)) && bad++ < 6) {
            u32 off = 0; while (off < CS_SZ && csA[off] == ((u8 *)(uintptr_t)CS_LO)[off]) off++;
            u32 t = 0; while (t < ntr && t < ntrA && trA[t] == tr[t]) t++;
            printf("289BA0 MISMATCH seed %u (n %u flags %x depth %u s3 %x s4 %x): v0 %08x/%08x trace %u/%u (first diff %u), mem diff at %08x\n",
                   seed, n, flags, depth, s3, s4, rv[0], rv[1], ntrA, ntr, t, CS_LO + off);
        }
    }
    printf("func_00289BA0 / func_00289F10: %ld walks (%ld calls), %ld mismatches\n", n_, calls, bad);
    return bad != 0;
}

/* ---- Matrix4_Multiply (func_005184C0, VU0 macro code): translated original vs native on random matrices (mixed
 * magnitudes, +-0, inf, NaN, denormals), unaligned / aliased operands; compared bitwise: the destination, the VU0
 * register file (vf0-vf31, ACC), v0 ---- */
extern "C" {
float dc_vu0_vf[32][4] __attribute__((aligned(16))), dc_vu0_acc[4], dc_vu0_q, dc_vu0_i, dc_vu0_sink[4];
u32 dc_vu0_vi[32];
u32 Matrix4_Multiply(u32, u32, u32);
u32 mat4_ref(u32, u32, u32);   /* tests/asm_c/mat4_ref.c */
}
#define M4_LO 0x00E00000u
static float m4_val(u32 h) {
    static const u32 sp[] = {0x00000000u, 0x80000000u, 0x7F800000u, 0xFF800000u, 0x7FC00000u, 0x00000001u, 0x807FFFFFu, 0x7F7FFFFFu};
    u32 b;
    switch (h & 7) {
    case 0: b = sp[(h >> 3) & 7]; break;
    case 1: case 2: b = (h & 0x807FFFFFu) | ((0x70u + ((h >> 8) & 0x1F)) << 23); break;   /* ~[2^-15, 2^16] */
    default: b = (h & 0x807FFFFFu) | ((0x60u + ((h >> 8) & 0x3F)) << 23); break;        /* wider */
    }
    float f; memcpy(&f, &b, 4); return f;
}
/* word compare, any NaN equal to any NaN: the host's NaN payload depends on the operand order GCC picks for a
 * commutative fmul / fadd; the SH-4 FPU returns its one default qNaN whatever the inputs */
static int m4_diff(const u8 *x, const u8 *y, u32 n) {
    for (u32 k = 0; k < n; k += 4) {
        u32 a, b; memcpy(&a, x + k, 4); memcpy(&b, y + k, 4);
        if (a != b && !((a & 0x7FFFFFFFu) > 0x7F800000u && (b & 0x7FFFFFFFu) > 0x7F800000u)) return 1;
    }
    return 0;
}
int test_m4(void) {
    long bad = 0, n_ = 0;
    static u8 vs[2][sizeof dc_vu0_vf + 16], mem[2][0x200];
    for (u32 seed = 1; seed <= 200000; seed++) {
        seedv = seed * 0x94D049BB133111EBull;
        for (u32 k = 0; k < 0x200 / 4; k++) { float f = m4_val(hsh(seed, k)); memcpy((void *)(uintptr_t)(M4_LO + 4 * k), &f, 4); }
        for (u32 k = 0; k < 32; k++) for (u32 l = 0; l < 4; l++) dc_vu0_vf[k][l] = (float)(int)(hsh(seed, 1000 + 4 * k + l) & 0xFF);
        for (u32 l = 0; l < 4; l++) dc_vu0_acc[l] = (float)l;
        const u32 m = hsh(seed, 9);
        const u32 a1 = M4_LO + 0x40 * (m & 3) + ((m >> 2) & 15), a2 = M4_LO + 0x40 * ((m >> 6) & 3) + ((m >> 8) & 15);
        const u32 a0 = (m >> 12) & 1 ? a1 : M4_LO + 0x100 + 0x40 * ((m >> 13) & 3) + ((m >> 15) & 15);
        static u8 sv[0x200]; static float svf[32][4], sacc[4];
        memcpy(sv, (void *)(uintptr_t)M4_LO, 0x200); memcpy(svf, dc_vu0_vf, sizeof svf); memcpy(sacc, dc_vu0_acc, 16);
        u32 rv[2];
        for (int v = 0; v < 2; v++) {
            memcpy((void *)(uintptr_t)M4_LO, sv, 0x200); memcpy(dc_vu0_vf, svf, sizeof svf); memcpy(dc_vu0_acc, sacc, 16); h_sp = 0;
            rv[v] = v ? mat4_ref(a0, a1, a2) : Matrix4_Multiply(a0, a1, a2);
            memcpy(mem[v], (void *)(uintptr_t)M4_LO, 0x200); memcpy(vs[v], dc_vu0_vf, sizeof dc_vu0_vf); memcpy(vs[v] + sizeof dc_vu0_vf, dc_vu0_acc, 16);
        }
        n_++;
        const int dm = m4_diff(mem[0], mem[1], 0x200), dv = m4_diff(vs[0], vs[1], sizeof vs[0]);
        if ((rv[0] != rv[1] || dm || dv) && bad++ < 6)
            printf("Matrix4_Multiply MISMATCH seed %u (dst %08x a %08x b %08x): mem %d vu0 %d v0 %08x/%08x\n", seed, a0, a1, a2, dm, dv,
                   rv[0], rv[1]);
    }
    printf("Matrix4_Multiply: %ld products, %ld mismatches\n", n_, bad);
    return bad != 0;
}

/* ---- func_001F7B00 (switch-state step) with its translated leaf chain (002EA850 / 002EA860 / 002D97D0 / 002EA8B0 /
 * 002EA8A0 / 001F7C00 / 001F7C60) vs native: random state bytes (0, 1, 2, -1), input bytes, flag words; the 0x64 virtual
 * is the recording stub (may flip the current byte). Compared: memory, trace (resolves + call arguments), v0 ---- */
extern "C" {
u32 func_001F7B00(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 __wrap_func_001F7B00(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
}
#define SW_LO 0x00E10000u
#define SW_SZ 0x00012000u
#define SW_VT 0x00E20000u
#define SW_IN 0x00E21000u
static u8 swS[SW_SZ], swA[SW_SZ];
int test_sw(void) {
    long bad = 0, n_ = 0;
    static const int8_t sv[4] = {0, 1, 2, -1};
    for (u32 seed = 1; seed <= 3000; seed++) {
        seedv = seed * 0xBF58476D1CE4E5B9ull;
        memset((void *)(uintptr_t)SW_LO, 0, SW_SZ);
        M32(SW_VT + 0x64) = 0x00100064u;
        for (u32 k = 0; k < 16; k++) *(volatile u8 *)(uintptr_t)(SW_IN + k) = (u8)sv[hsh(seed, 50 + k) & 3];
        for (u32 j = 0; j < 256; j++) {
            const u32 s = SW_LO + 0x100 * j, o = s + 0xA8, h = hsh(seed, 100 + j);
            M32(s + 0x1C) = SW_VT; M32(s + 0x54) = hsh(seed, 1000 + j); M32(s + 0x80) = hsh(seed, 2000 + j);
            *(volatile int8_t *)(uintptr_t)(o + 0xC) = (h & 3) ? sv[(h >> 2) & 3] : 0;
            *(volatile int8_t *)(uintptr_t)(o + 0xD) = sv[(h >> 4) & 3];
            *(volatile int8_t *)(uintptr_t)(o + 0xE) = sv[(h >> 6) & 3];
            M32(o + 4) = SW_IN + ((h >> 8) & 15); M32(o + 8) = SW_IN + ((h >> 12) & 15);
        }
        memcpy(swS, (void *)(uintptr_t)SW_LO, SW_SZ);
        static u32 rv[2][256];
        for (int v = 0; v < 2; v++) {
            memcpy((void *)(uintptr_t)SW_LO, swS, SW_SZ);
            ntr = 0; ncall = 0; h_sp = 0;
            for (u32 j = 0; j < 256; j++) {
                const u32 s = SW_LO + 0x100 * j;
                rv[v][j] = (v ? __wrap_func_001F7B00 : func_001F7B00)(s, 0x1111u * j, 0x2222u, 0x3333u, 0x4444u, 0x5555u, 0x6666u, 0x7777u,
                                                                    1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, (f32)j);
            }
            if (!v) { memcpy(swA, (void *)(uintptr_t)SW_LO, SW_SZ); memcpy(trA, tr, ntr * 4); ntrA = ntr; }
        }
        n_ += 256;
        if ((memcmp(rv[0], rv[1], sizeof rv[0]) || memcmp(swA, (void *)(uintptr_t)SW_LO, SW_SZ) || ntrA != ntr || memcmp(trA, tr, ntr * 4)) &&
            bad++ < 6) {
            u32 off = 0; while (off < SW_SZ && swA[off] == ((u8 *)(uintptr_t)SW_LO)[off]) off++;
            printf("1F7B00 MISMATCH seed %u: v0 %d, trace %u/%u, mem diff at %08x\n", seed, memcmp(rv[0], rv[1], sizeof rv[0]) != 0, ntrA,
                   ntr, SW_LO + off);
        }
    }
    printf("func_001F7B00: %ld steps, %ld mismatches\n", n_, bad);
    return bad != 0;
}

/* ---- func_00109E00 (timer-owner tree update) with its translated leaves (0010BBE0, 0010C0E0 + erase 0010C8A0,
 * 000FEA60) vs native: random binary trees (parent pointers with colour bits, header left = root), owners shared by
 * tree nodes (first byte 0 / 1, list count 0 / n), circular owner lists of 0-12 timers (NaN, -0, t == dt, t just
 * above dt, random short / long), smart-pointer fields 0 or counted (never reaching 0), the expiry virtual recording
 * (owner, value) and changing state. Compared: memory, trace (virtual calls, frees), v0 ---- */
extern "C" {
u32 func_00109E00(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 __wrap_func_00109E00(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
extern volatile u32 dc_gf_timers;   /* "some owner may have a timer": set by the list / tree inserts, which are not in this test */
}
#define TT_LO 0x00E40000u
#define TT_SZ 0x00010000u
static u8 ttS[TT_SZ], ttA[TT_SZ];
static void tt_f(u32 a, f32 v) { *(volatile f32 *)(uintptr_t)a = v; }
int test_tt(void) {
    long bad = 0, n_ = 0, calls = 0, idle = 0;
    static const f32 dts[6] = {0.0166667f, 0.0333333f, 0.5f, 0.0f, 1.25f, 0.1f};
    for (u32 seed = 1; seed <= 20000; seed++) {
        seedv = seed * 0x94D049BB133111EBull;
        memset((void *)(uintptr_t)TT_LO, 0, TT_SZ);
        const u32 t = TT_LO, vt = TT_LO + 0x1F00, n = hsh(seed, 1) % 41, lng = hsh(seed, 2) & 1;
        const f32 dt = dts[hsh(seed, 3) % 6];
        M32(vt + 0x10) = 0x00100070u;
        u32 root = 0;
        for (u32 k = 0; k < n; k++) {
            const u32 nd = TT_LO + 0x100 + 0x20 * k, key = hsh(seed, 100 + k), col = hsh(seed, 200 + k) & 1;
            M32(nd + 0xC) = key;
            if (!root) { root = nd; M32(nd + 8) = (t + 4) | col; continue; }
            u32 p = root;
            for (;;) {
                const u32 side = key < M32(p + 0xC) ? 0 : 4;
                if (M32(p + side)) { p = M32(p + side); continue; }
                M32(p + side) = nd; M32(nd + 8) = p | col; break;
            }
        }
        u32 lm = root; while (lm && M32(lm)) lm = M32(lm);
        const u32 hc = hsh(seed, 4);
        M32(t) = n ? ((hc & 7) == 0 ? 0 : n) : ((hc & 7) == 0 ? 5 : 0);
        M32(t + 4) = root; M32(t + 8) = hsh(seed, 5); M32(t + 0xC) = n ? lm : t + 4;
        tt_nown = 1 + hsh(seed, 6) % 32;
        u32 ln = 0;
        for (u32 j = 0; j < tt_nown; j++) {
            const u32 o = TT_LO + 0x1000 + 0x40 * j, h = hsh(seed, 300 + j), m = h % 13, e = o + 0x20;
            tt_own[j] = o;
            M32(o) = hsh(seed, 400 + j) & ~0xFFu; *(volatile u8 *)(uintptr_t)o = ((h >> 4) & 7) == 0;
            M32(o + 0x1C) = ((h >> 7) & 7) == 0 || seed % 8 == 0 ? 0 : ((h >> 7) & 7) == 1 ? hsh(seed, 500 + j) | 1 : m;
            M32(o + 0x28) = vt;
            u32 prev = e;
            for (u32 q = 0; q < m; q++, ln++) {
                const u32 nd = TT_LO + 0x2000 + 0x20 * ln, g = hsh(seed, 1000 + ln);
                M32(prev + 4) = nd; M32(nd) = prev; prev = nd;
                f32 tv;
                switch (g & 7) {
                case 0: { const u32 nanb = 0x7FC00000u; memcpy(&tv, &nanb, 4); break; }
                case 1: tv = -0.0f; break;
                case 2: tv = dt; break;
                case 3: tv = nextafterf(dt, 1e30f); break;
                default: tv = lng ? 2.0f + (f32)((g >> 8) % 1000) / 100.0f : (f32)((g >> 8) % 1000) / 200.0f - 0.5f;
                }
                if (lng && (g & 7) < 4) tv = 3.0f;
                tt_f(nd + 8, tv); M32(nd + 0xC) = hsh(seed, 2000 + ln);
                if ((g >> 20) & 1) {
                    const u32 r = TT_LO + 0x8000 + 0x20 * ln;
                    M32(r) = 2 + ((g >> 21) & 3); M32(r + 8) = hsh(seed, 3000 + ln) | 1; M32(nd + 0x10) = r;
                }
            }
            M32(prev + 4) = e; M32(e) = prev;
        }
        for (u32 k = 0; k < n; k++) M32(TT_LO + 0x100 + 0x20 * k + 0x10) = tt_own[hsh(seed, 600 + k) % tt_nown];
        memcpy(ttS, (void *)(uintptr_t)TT_LO, TT_SZ);
        u32 rv[2];
        for (int v = 0; v < 2; v++) {
            memcpy((void *)(uintptr_t)TT_LO, ttS, TT_SZ);
            ntr = 0; ncall = 0; h_sp = 0; dc_gf_timers = 1;
            rv[v] = (v ? __wrap_func_00109E00 : func_00109E00)(t, hsh(seed, 7), hsh(seed, 8), 0x3333u, 0x4444u, 0x5555u, 0x6666u, 0x7777u,
                                                              dt, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f);
            if (!v) { memcpy(ttA, (void *)(uintptr_t)TT_LO, TT_SZ); memcpy(trA, tr, ntr * 4); ntrA = ntr; }
        }
        n_++; calls += ncall;
        /* the note after the walk: 0 only when every owner's list is empty; then the next walk must have nothing to do either */
        u32 used = 0;
        for (u32 k = 0; k < n; k++) used |= M32(M32(TT_LO + 0x100 + 0x20 * k + 0x10) + 0x1C);
        if (M32(t) && !ncall && (used != 0) != (dc_gf_timers != 0) && bad++ < 6) printf("109E00 seed %u: note %u, lists in use %u\n", seed, dc_gf_timers, used != 0);
        if (M32(t) && used && !dc_gf_timers && bad++ < 6) printf("109E00 seed %u: a list in use is not noted\n", seed);
        if (!dc_gf_timers) {
            idle++;
            __wrap_func_00109E00(t, 0, 0, 0, 0, 0, 0, 0, dt, 0, 0, 0, 0, 0, 0, 0);
            if (dc_gf_timers && bad++ < 6) printf("109E00 seed %u: idle walk set the note\n", seed);
        }
        if ((rv[0] != rv[1] || memcmp(ttA, (void *)(uintptr_t)TT_LO, TT_SZ) || ntrA != ntr || memcmp(trA, tr, ntr * 4)) && bad++ < 6) {
            u32 off = 0; while (off < TT_SZ && ttA[off] == ((u8 *)(uintptr_t)TT_LO)[off]) off++;
            printf("109E00 MISMATCH seed %u (n %u owners %u): v0 %08x/%08x trace %u/%u, mem diff at %08x\n", seed, n, tt_nown, rv[0], rv[1],
                   ntrA, ntr, TT_LO + off);
        }
    }
    printf("func_00109E00: %ld walks (%ld expiry calls, %ld without a timer), %ld mismatches\n", n_, calls, idle, bad);
    return bad != 0 || idle < 500;
}

/* ---- texture-swap list lookups func_00509500 / func_005096A0 (translated from the binary) vs native: random lists
 * of 0-64 nodes with duplicate keys and key 0, the lookup key absent / present / 0, empty count with nodes, the
 * cached (key, b) pair matching or not, node +0x2C 0 / set; the callees record their arguments, 00509C50 may set
 * node +0x2C, 00509D80 may rewrite the node's +0x1C word (re-read after it), 0051EDE0 returns a hash. Compared:
 * memory, trace, return values ---- */
extern "C" {
u32 func_00509500(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 func_005096A0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 __wrap_func_00509500(u32, u32, u32);
u32 __wrap_func_005096A0(u32, u32);
u32 func_00509C50(u32 a0, u32 a1) {
    T(0x9C50); T(a0); T(a1); const u32 h = hsh(++ncall, a0 ^ a1);
    if (h & 1) M32(a0 + 0x24) = h | 1;
    return h;
}
u32 func_00509D80(u32 a0, u32 a1) {
    T(0x9D80); T(a0); T(a1); const u32 h = hsh(++ncall, a0 + a1);
    if ((h & 3) == 0) M32(a0 + 0x14) = h;
    return h;
}
u32 func_0051EDE0(u32 a0) { T(0xEDE0); T(a0); return hsh(++ncall, a0); }
}
#define TX_LO 0x00E60000u
#define TX_SZ 0x00004000u
static u8 txS[TX_SZ], txA[TX_SZ];
extern "C" {   /* list changes: the native drops its lookup memo, the change itself is made by the test */
u32 __real_func_0050A020(u32, u32, u32, u32) { return 0; }
u32 __real_func_0050A0E0(u32, u32, u32, u32) { return 0; }
u32 __real_func_0050A170(u32, u32, u32, u32) { return 0; }
u32 __wrap_func_0050A020(u32, u32, u32, u32); u32 __wrap_func_0050A0E0(u32, u32, u32, u32); u32 __wrap_func_0050A170(u32, u32, u32, u32);
}
int test_tx(void) {
    long bad = 0, n_ = 0;
    for (u32 seed = 1; seed <= 40000; seed++) {
        seedv = seed * 0xD6E8FEB86659FD93ull;
        memset((void *)(uintptr_t)TX_LO, 0, TX_SZ);
        const u32 s = TX_LO, kp = TX_LO + 0x80, n = hsh(seed, 1) % 65, nk = 1 + hsh(seed, 2) % 12;
        M32(s + 8) = hsh(seed, 3); M32(s + 0x14) = (hsh(seed, 4) & 7) == 0 ? 0 : n ? n : (hsh(seed, 4) & 8) >> 3;
        for (u32 k = 0; k < 0x48; k += 4) if (k != 0x14 && k != 0x18 && k != 0x1C && k != 8) M32(s + k) = hsh(seed, 10 + k);
        u32 prev = s + 0x18;
        for (u32 k = 0; k < n; k++) {
            const u32 nd = TX_LO + 0x100 + 0x40 * k, g = hsh(seed, 100 + k);
            M32(prev + 4) = nd; M32(nd) = prev; prev = nd;
            M32(nd + 0x10) = (g & 15) == 0 ? 0 : 0x1000 + (g >> 4) % nk;
            M32(nd + 0x1C) = hsh(seed, 200 + k); M32(nd + 0x2C) = (g >> 8) & 1 ? hsh(seed, 300 + k) : 0;
            M32(nd + 0x8) = hsh(seed, 400 + k);
        }
        M32(prev + 4) = s + 0x18; M32(s + 0x18) = prev;
        const u32 hk = hsh(seed, 5);
        M32(kp) = (hk & 7) == 0 ? 0 : 0x1000 + (hk >> 3) % (nk + 2);
        const u32 b = (hk >> 12) & 3;
        if ((hk >> 16) & 1) { M32(s + 0xC) = M32(kp); M32(s + 0x10) = (hk >> 17) & 1 ? b : b ^ 1; }
        memcpy(txS, (void *)(uintptr_t)TX_LO, TX_SZ);
        u32 rv[2][12] = {};
        for (int v = 0; v < 2; v++) {
            memcpy((void *)(uintptr_t)TX_LO, txS, TX_SZ);
            ntr = 0; ncall = 0; h_sp = 0;
            if (v) __wrap_func_0050A170(0, 0, 0, 0);   /* another list at the same address */
            for (u32 q = 0; q < 5; q++) {   /* a run of lookups; between them a node unlinked (left in memory), or its key given to another */
                const u32 g = hsh(seed, 600 + q), nd = TX_LO + 0x100 + 0x40 * (n ? (g >> 4) % n : 0);
                M32(kp + 4) = 0x1000 + (g >> 12) % (nk + 2);
                rv[v][2 + q] = v ? __wrap_func_005096A0(s, kp + 4) : func_005096A0(s, kp + 4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                if (n && (g & 3) == 0 && M32(nd)) {
                    M32(M32(nd) + 4) = M32(nd + 4); M32(M32(nd + 4)) = M32(nd); M32(nd) = 0;
                    if (v) (g & 4 ? __wrap_func_0050A020 : __wrap_func_0050A0E0)(0, 0, 0, 0);
                }
            }
            if (v) { rv[v][0] = __wrap_func_005096A0(s, kp); rv[v][1] = __wrap_func_00509500(s, kp, b); }
            else {
                rv[v][0] = func_005096A0(s, kp, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                rv[v][1] = func_00509500(s, kp, b, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            }
            if (!v) { memcpy(txA, (void *)(uintptr_t)TX_LO, TX_SZ); memcpy(trA, tr, ntr * 4); ntrA = ntr; }
        }
        n_++;
        if ((memcmp(rv[0], rv[1], sizeof rv[0]) || memcmp(txA, (void *)(uintptr_t)TX_LO, TX_SZ) || ntrA != ntr || memcmp(trA, tr, ntr * 4)) &&
            bad++ < 6) {
            u32 off = 0; while (off < TX_SZ && txA[off] == ((u8 *)(uintptr_t)TX_LO)[off]) off++;
            printf("509500/5096A0 MISMATCH seed %u (n %u): v0 %08x %08x / %08x %08x trace %u/%u, mem diff at %08x\n", seed, n, rv[0][0],
                   rv[0][1], rv[1][0], rv[1][1], ntrA, ntr, TX_LO + off);
        }
    }
    printf("func_00509500 / func_005096A0: %ld lookups, %ld mismatches\n", n_, bad);
    return bad != 0;
}

/* ---- Havok wavelet block decode func_005465C0 (translated from the binary) vs native: bits 0-17 and 20 (8 and 16
 * weighted), 0-6 raw words, payload 0-0x300 bytes of random mask / stream bytes (mask density varied), random fill
 * word. Compared: the whole block (dst and the input), return value ---- */
extern "C" {
u32 func_005465C0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 __wrap_func_005465C0(u32, u32, u32, u32);
}
#define HK_LO 0x00E70000u
#define HK_SZ 0x00010000u
static u8 hkS[HK_SZ], hkA[HK_SZ];
int test_hk1(void) {
    long bad = 0, n_ = 0;
    static const u32 bsel[24] = {8, 8, 8, 16, 16, 16, 0, 1, 2, 3, 4, 5, 6, 7, 9, 10, 11, 12, 13, 14, 15, 17, 20, 8};
    for (u32 seed = 1; seed <= 30000; seed++) {
        seedv = seed * 0x9FB21C651E98DF25ull;
        const u32 h = HK_LO, src = HK_LO + 0x100, dst = HK_LO + 0x4000;
        const u32 bits = bsel[hsh(seed, 1) % 24], n0 = hsh(seed, 2) % 7, pay = hsh(seed, 3) % 0x301, dens = hsh(seed, 4) % 4;
        for (u32 k = 0; k < HK_SZ; k += 4) M32(HK_LO + k) = hsh(seed, 1000 + k);
        M32(h) = bits; M32(h + 4) = hsh(seed, 5); M32(h + 8) = n0;
        const u32 nel = bits ? (pay * 8) / bits : 0, mb = (nel + 7) >> 3;
        for (u32 k = 0; k < mb; k++) {   /* fill-mask density: none / sparse / random / all */
            const u32 g = hsh(seed, 50000 + k);
            *(volatile u8 *)(uintptr_t)(src + 4 * n0 + k) = dens == 0 ? 0 : dens == 1 ? (u8)(g & (g >> 8) & (g >> 16)) : dens == 2 ? (u8)g : 0xFF;
        }
        memcpy(hkS, (void *)(uintptr_t)HK_LO, HK_SZ);
        u32 rv[2];
        for (int v = 0; v < 2; v++) {
            memcpy((void *)(uintptr_t)HK_LO, hkS, HK_SZ);
            ntr = 0; ncall = 0; h_sp = 0;
            rv[v] = v ? __wrap_func_005465C0(src, h, dst, 4 * n0 + pay)
                      : func_005465C0(src, h, dst, 4 * n0 + pay, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            if (!v) memcpy(hkA, (void *)(uintptr_t)HK_LO, HK_SZ);
        }
        n_++;
        if ((rv[0] != rv[1] || memcmp(hkA, (void *)(uintptr_t)HK_LO, HK_SZ)) && bad++ < 6) {
            u32 off = 0; while (off < HK_SZ && hkA[off] == ((u8 *)(uintptr_t)HK_LO)[off]) off++;
            printf("5465C0 MISMATCH seed %u (bits %u n0 %u pay %u dens %u): v0 %08x/%08x, mem diff at %08x\n", seed, bits, n0, pay, dens,
                   rv[0], rv[1], HK_LO + off);
        }
    }
    printf("func_005465C0: %ld blocks, %ld mismatches\n", n_, bad);
    return bad != 0;
}

/* ---- func_005469F0 (dequantise) translated vs native: bits 8 (count % 4 == 0: the VU0 path, else scalar), 16, 0-20;
 * 0-5 raw floats; dst 4-aligned (VU0 stores align down to 16); scale / offset from a list with 0, -0, denormal, huge
 * values; the table init stub (records all 16 arguments) sets the flag or not. Compared: memory, VU0 VF0-VF11 / ACC,
 * trace, v0 ---- */
extern "C" {
u32 func_005469F0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 __wrap_func_005469F0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 func_00546DE0(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14, f32 f15, f32 f16, f32 f17,
                  f32 f18, f32 f19) {
    T(0x46DE); T(a0); T(a1); T(a2); T(a3); T(t0); T(t1); T(t2); T(t3);
    T(fbits(f12)); T(fbits(f13)); T(fbits(f14)); T(fbits(f15)); T(fbits(f16)); T(fbits(f17)); T(fbits(f18)); T(fbits(f19));
    const u32 h = hsh(++ncall, a0 ^ a1);
    if (h & 3) *(volatile u8 *)(uintptr_t)0x008A4658u = 1;
    return h;
}
}
static u32 hk_f(u32 g) {
    static const u32 sp[8] = {0x00000000u, 0x80000000u, 0x00000123u, 0x7F000000u, 0x3F800000u, 0xBF000000u, 0x42C80000u, 0x3C23D70Au};
    if ((g & 3) == 0) return sp[(g >> 2) & 7];
    f32 f = ((f32)(int32_t)(g >> 8) / 8388608.0f) * (f32)(1 + ((g >> 4) & 15)); u32 u; memcpy(&u, &f, 4); return u;
}
int test_hk2(void) {
    long bad = 0, n_ = 0, calls = 0;
    static const u32 bsel[16] = {8, 8, 8, 8, 8, 16, 16, 2, 1, 3, 5, 7, 12, 15, 17, 20};   /* bits 0 never ends the bit-stream loop (the original too) */
    for (u32 seed = 1; seed <= 30000; seed++) {
        seedv = seed * 0xBF58476D1CE4E5B9ull;
        const u32 h = HK_LO, src = HK_LO + 0x100, dst = HK_LO + 0x4000 + 4 * (hsh(seed, 9) % 8);
        const u32 bits = bsel[hsh(seed, 1) % 16], nraw = hsh(seed, 2) % 6, sel = hsh(seed, 3);
        u32 cnt = sel % 301; if (bits == 8 && (sel >> 12) & 1) cnt &= ~3u;
        for (u32 k = 0; k < HK_SZ; k += 4) M32(HK_LO + k) = hsh(seed, 1000 + k);
        *(volatile u8 *)(uintptr_t)h = (u8)bits; *(volatile u8 *)(uintptr_t)(h + 1) = (u8)nraw;
        M32(h + 4) = hk_f(hsh(seed, 4)); M32(h + 8) = hk_f(hsh(seed, 5));
        for (u32 k = 0; k < 0x400; k += 4) M32(0x00819390u + k) = hk_f(hsh(seed, 7000 + k));
        memcpy(hkS, (void *)(uintptr_t)HK_LO, HK_SZ);
        static u8 tbS[0x400]; memcpy(tbS, (void *)(uintptr_t)0x00819390u, 0x400);
        const u8 flag0 = (hsh(seed, 6) & 7) == 0 ? 0 : 1;
        u32 rv[2]; f32 vuA[13][4];
        for (int v = 0; v < 2; v++) {
            memcpy((void *)(uintptr_t)HK_LO, hkS, HK_SZ); memcpy((void *)(uintptr_t)0x00819390u, tbS, 0x400);
            *(volatile u8 *)(uintptr_t)0x008A4658u = flag0;
            for (int r = 0; r < 12; r++) for (int l = 0; l < 4; l++) { const u32 g = hsh(seed, 9000 + 4 * r + l); memcpy(&dc_vu0_vf[r][l], &g, 4); }
            dc_vu0_vf[0][0] = dc_vu0_vf[0][1] = dc_vu0_vf[0][2] = 0.0f; dc_vu0_vf[0][3] = 1.0f;
            for (int l = 0; l < 4; l++) { const u32 g = hsh(seed, 9100 + l); memcpy(&dc_vu0_acc[l], &g, 4); }
            ntr = 0; ncall = 0; h_sp = 0;
            rv[v] = (v ? __wrap_func_005469F0 : func_005469F0)(src, h, dst, nraw + cnt, 0x1111u, 0x2222u, 0x3333u, 0x4444u, 1.0f, 2.0f, 3.0f,
                                                              4.0f, 5.0f, 6.0f, 7.0f, 8.0f);
            if (!v) {
                memcpy(hkA, (void *)(uintptr_t)HK_LO, HK_SZ); memcpy(trA, tr, ntr * 4); ntrA = ntr;
                memcpy(vuA, dc_vu0_vf, 12 * 16); memcpy(vuA[12], dc_vu0_acc, 16);
            }
        }
        n_++; calls += ncall;
        const int vud = memcmp(vuA, dc_vu0_vf, 12 * 16) || memcmp(vuA[12], dc_vu0_acc, 16);
        if ((rv[0] != rv[1] || vud || memcmp(hkA, (void *)(uintptr_t)HK_LO, HK_SZ) || ntrA != ntr || memcmp(trA, tr, ntr * 4)) && bad++ < 6) {
            u32 off = 0; while (off < HK_SZ && hkA[off] == ((u8 *)(uintptr_t)HK_LO)[off]) off++;
            printf("5469F0 MISMATCH seed %u (bits %u nraw %u cnt %u): v0 %08x/%08x vu %d trace %u/%u, mem diff at %08x\n", seed, bits, nraw, cnt,
                   rv[0], rv[1], vud, ntrA, ntr, HK_LO + off);
        }
    }
    printf("func_005469F0: %ld blocks (%ld init calls), %ld mismatches\n", n_, calls, bad);
    return bad != 0;
}

/* ---- func_00547380 (inverse transform) translated vs native: n 0-300 (levels up to 256), data of random / special
 * floats, random coefficient tables, the two table-copy flags 0 / 1; the interleave stub (records the argument
 * registers except t1, a frame address in the translation) rotates the 2s values. Compared: memory, trace, v0 ---- */
extern "C" {
u32 func_00547380(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 __wrap_func_00547380(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 func_005470A0(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32, u32 t2, u32 t3, f32 f12, f32 f13, f32 f14, f32 f15, f32 f16, f32 f17,
                  f32 f18, f32 f19) {
    T(0x70A0); T(a0); T(a1); T(a2); T(a3); T(t0); T(t2); T(t3);
    T(fbits(f12)); T(fbits(f13)); T(fbits(f14)); T(fbits(f15)); T(fbits(f16)); T(fbits(f17)); T(fbits(f18)); T(fbits(f19));
    const u32 h = hsh(++ncall, a2), r = a2 ? h % a2 : 0;
    static u32 tmp[1024];
    for (u32 i = 0; i < a2 && i < 1024; i++) tmp[i] = M32(a1 + 4 * ((i + r) % a2));
    for (u32 i = 0; i < a2 && i < 1024; i++) M32(a0 + 4 * i) = tmp[i];
    return h;
}
}
int test_hk3(void) {
    long bad = 0, n_ = 0, calls = 0;
    for (u32 seed = 1; seed <= 20000; seed++) {
        seedv = seed * 0x94D049BB133111EBull;
        const u32 d = HK_LO + 0x1000 + 4 * (hsh(seed, 9) % 4), n = hsh(seed, 1) % 301;
        for (u32 k = 0; k < HK_SZ; k += 4) M32(HK_LO + k) = hk_f(hsh(seed, 1000 + k));
        for (u32 k = 0; k < 0x200; k += 4) M32(0x00819400u + k) = hk_f(hsh(seed, 7000 + k));
        memcpy(hkS, (void *)(uintptr_t)HK_LO, HK_SZ);
        static u8 tbS[0x200]; memcpy(tbS, (void *)(uintptr_t)0x00819400u, 0x200);
        const u8 fa = (hsh(seed, 2) & 3) != 0, fb = (hsh(seed, 3) & 3) != 0;
        u32 rv[2]; static u8 tbA[0x200]; u8 flA[2] = {0, 0};
        for (int v = 0; v < 2; v++) {
            memcpy((void *)(uintptr_t)HK_LO, hkS, HK_SZ); memcpy((void *)(uintptr_t)0x00819400u, tbS, 0x200);
            *(volatile u8 *)(uintptr_t)0x008A4660u = fa; *(volatile u8 *)(uintptr_t)0x008A4668u = fb;
            ntr = 0; ncall = 0; h_sp = 0;
            rv[v] = (v ? __wrap_func_00547380 : func_00547380)(d, n, 0x2222u, 0x3333u, 0x4444u, 0x5555u, 0x6666u, 0x7777u, 1.0f, 2.0f, 3.0f, 4.0f,
                                                              5.0f, 6.0f, 7.0f, 8.0f);
            if (!v) {
                memcpy(hkA, (void *)(uintptr_t)HK_LO, HK_SZ); memcpy(trA, tr, ntr * 4); ntrA = ntr;
                memcpy(tbA, (void *)(uintptr_t)0x00819400u, 0x200);
                flA[0] = *(volatile u8 *)(uintptr_t)0x008A4660u; flA[1] = *(volatile u8 *)(uintptr_t)0x008A4668u;
            }
        }
        n_++; calls += ncall;
        const int td = memcmp(tbA, (void *)(uintptr_t)0x00819400u, 0x200) || flA[0] != *(volatile u8 *)(uintptr_t)0x008A4660u ||
                       flA[1] != *(volatile u8 *)(uintptr_t)0x008A4668u;
        if ((rv[0] != rv[1] || td || memcmp(hkA, (void *)(uintptr_t)HK_LO, HK_SZ) || ntrA != ntr || memcmp(trA, tr, ntr * 4)) && bad++ < 6) {
            u32 off = 0; while (off < HK_SZ && hkA[off] == ((u8 *)(uintptr_t)HK_LO)[off]) off++;
            u32 t = 0; while (t < ntr && t < ntrA && trA[t] == tr[t]) t++;
            printf("547380 MISMATCH seed %u (n %u): v0 %08x/%08x tables %d trace %u/%u (first diff %u), mem diff at %08x\n", seed, n, rv[0], rv[1],
                   td, ntrA, ntr, t, HK_LO + off);
        }
    }
    printf("func_00547380: %ld transforms (%ld interleaves), %ld mismatches\n", n_, calls, bad);
    return bad != 0;
}

/* ---- CSD scene update walk func_0028C0A0 (+ 0028C150 / 0028C200 / getter 0028C810, translated) vs native: 0-5
 * layers of 0-32 casts from a shared pool (kind 0-3, on / off), nodes busy / ready mixed, the getter's guard byte
 * 0 / set; the per-cast updates record their arguments (what the decomp callees read) and change later casts, nodes
 * and the layer's cast count. Compared: memory, guard, trace, v0 ---- */
extern "C" {
u32 func_0028C0A0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 func_0028C810(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 __wrap_func_0028C0A0(u32, u32, u32, u32);
u32 __wrap_func_0028C810(void);
u32 __real_func_0028C810(void) { return func_0028C810(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0); }
u32 func_0028C770(u32 a0) { T(0xC770); T(a0); return 0; }
/* func_00539F80 (__register_global_object): the task test's recording stub above */
u32 func_0028CC20(u32 a0) { T(0xCC20); T(a0); return hsh(++ncall, a0); }
u32 func_0028CC60(u32 a0) { T(0xCC60); T(a0); return hsh(++ncall, a0 + 1); }
u32 func_0028C2D0(u32 a0, u32 a1, u32 a2, u32 a3) {
    T(0xC2D0); T(a0); T(a1); T(a2); T(a3); const u32 h = hsh(++ncall, a1 ^ a3);
    if ((h & 7) == 0) M32(a3 + 0x144 + 0x20) ^= 1;          /* the next node turns busy / idle */
    if ((h & 0x38) == 0) M32(a1 + 8) ^= 1;                   /* this cast turns off / on (shared casts) */
    return h;
}
u32 func_0028C400(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0) {
    T(0xC400); T(a0); T(a1); T(a2); T(a3); T(t0); const u32 h = hsh(++ncall, a1 ^ t0);
    if ((h & 7) == 1) M32(a1 + 4) = (h >> 8) & 3;            /* kind change (shared casts) */
    if ((h & 0x1F) == 2 && (int32_t)M32(M32(a0 + 0x28)) > 0) M32(M32(a0 + 0x28)) -= 1;   /* layer 0 loses a cast */
    if ((h & 0x3F) == 3) M32(t0 + 0x140) = 0;                /* this node no longer ready */
    return h;
}
}
#define CU_LO 0x00E80000u
#define CU_SZ 0x00020000u
static u8 cuS[CU_SZ], cuA[CU_SZ];
int test_cu(void) {
    long bad = 0, n_ = 0, calls = 0;
    for (u32 seed = 1; seed <= 20000; seed++) {
        seedv = seed * 0xD1B54A32D192ED03ull;
        memset((void *)(uintptr_t)CU_LO, 0, CU_SZ);
        const u32 a = CU_LO, d = CU_LO + 0x80, L = CU_LO + 0x100, M = CU_LO + 0x200, nl = hsh(seed, 1) % 6;
        M32(a + 0x24) = nl; M32(a + 0x28) = L; M32(d + 4) = M;
        for (u32 k = 0; k < 64; k++) {
            const u32 c = CU_LO + 0x2000 + 16 * k, g = hsh(seed, 100 + k);
            M32(c + 4) = g & 3; M32(c + 8) = (g >> 2) & 3 ? 1 : 0; M32(c) = hsh(seed, 200 + k);
        }
        for (u32 i = 0; i < nl; i++) {
            const u32 nc = hsh(seed, 10 + i) % 33, arr = CU_LO + 0x1000 + 0x100 * i, nodes = CU_LO + 0x4000 + 0x3000 * i;
            M32(L + 16 * i) = nc; M32(L + 16 * i + 4) = arr; M32(M + 16 * i + 4) = nodes;
            for (u32 j = 0; j < 33; j++) {
                M32(arr + 4 * j) = CU_LO + 0x2000 + 16 * (hsh(seed, 1000 + 64 * i + j) % 64);
                const u32 g = hsh(seed, 3000 + 64 * i + j), nd = nodes + 0x144 * j;
                M32(nd + 0x20) = (g & 3) == 0; M32(nd + 0x140) = (g >> 2) & 3 ? g | 1 : 0;
            }
        }
        const u8 guard = (hsh(seed, 2) & 3) == 0 ? 0 : (hsh(seed, 2) & 4) ? 0x80 : 1;
        memcpy(cuS, (void *)(uintptr_t)CU_LO, CU_SZ);
        u32 rv[2]; u8 gA = 0;
        for (int v = 0; v < 2; v++) {
            memcpy((void *)(uintptr_t)CU_LO, cuS, CU_SZ);
            *(volatile u8 *)(uintptr_t)0x00873160u = guard;
            ntr = 0; ncall = 0; h_sp = 0;
            rv[v] = v ? __wrap_func_0028C0A0(a, 0xB0B0u, 0xC0C0u, d) : func_0028C0A0(a, 0xB0B0u, 0xC0C0u, d, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            if (!v) { memcpy(cuA, (void *)(uintptr_t)CU_LO, CU_SZ); memcpy(trA, tr, ntr * 4); ntrA = ntr; gA = *(volatile u8 *)(uintptr_t)0x00873160u; }
        }
        n_++; calls += ncall;
        if ((rv[0] != rv[1] || gA != *(volatile u8 *)(uintptr_t)0x00873160u || memcmp(cuA, (void *)(uintptr_t)CU_LO, CU_SZ) || ntrA != ntr ||
             memcmp(trA, tr, ntr * 4)) && bad++ < 6) {
            u32 off = 0; while (off < CU_SZ && cuA[off] == ((u8 *)(uintptr_t)CU_LO)[off]) off++;
            u32 t = 0; while (t < ntr && t < ntrA && trA[t] == tr[t]) t++;
            printf("28C0A0 MISMATCH seed %u (layers %u guard %u): v0 %08x/%08x trace %u/%u (first diff %u), mem diff at %08x\n", seed, nl, guard,
                   rv[0], rv[1], ntrA, ntr, t, CU_LO + off);
        }
    }
    for (u32 g = 0; g < 256; g++) {   /* the getter alone, every guard byte */
        u32 r[2];
        for (int v = 0; v < 2; v++) {
            *(volatile u8 *)(uintptr_t)0x00873160u = (u8)g; ntr = 0;
            r[v] = v ? __wrap_func_0028C810() : func_0028C810(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            if (!v) { memcpy(trA, tr, ntr * 4); ntrA = ntr; }
        }
        if ((r[0] != r[1] || ntrA != ntr || memcmp(trA, tr, ntr * 4)) && bad++ < 6) printf("28C810 MISMATCH guard %02x\n", g);
    }
    printf("func_0028C0A0 / func_0028C810: %ld walks (%ld calls), %ld mismatches\n", n_, calls, bad);
    return bad != 0;
}

/* ---- func_00537B60 packet close (translated) vs native: p misaligned 0-12 B, chain index 0-3, flags bits 0 / 1, the
 * start word above / equal to / below p (qwc 0 and wrap), cursor misaligned, ctx bit 7 calling func_00537AE0 (a
 * recording stub). Compared: memory, trace, v0 ---- */
extern "C" {
u32 func_00537B60(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 __wrap_func_00537B60(u32, u32);
u32 func_00537AE0(u32 a0, u32 a1, u32 a2) { T(0x7AE0); T(a0); T(a1); T(a2); return hsh(++ncall, a1 ^ a2); }
}
#define PK_LO 0x00EA0000u
#define PK_SZ 0x00004000u
static u8 pkS[PK_SZ], pkA[PK_SZ];
int test_pk(void) {
    long bad = 0, n_ = 0;
    for (u32 seed = 1; seed <= 100000; seed++) {
        seedv = seed * 0x2545F4914F6CDD1Dull;
        for (u32 k = 0; k < PK_SZ; k += 4) M32(PK_LO + k) = hsh(seed, k);
        const u32 ctx = PK_LO, idx = hsh(seed, 1) % 4, c = ctx + 64 * idx, p = PK_LO + 0x2000 + 4 * (hsh(seed, 2) % 64);
        *(volatile uint16_t *)(uintptr_t)(ctx + 4) = (uint16_t)idx;
        M32(ctx) = hsh(seed, 3); M32(ctx + 0x10) = hsh(seed, 4) & 3;
        const u32 g = hsh(seed, 5) % 8;
        M32(c + 0x30) = g == 0 ? (p + 15) & ~15u : g == 1 ? p + 0x100 : ((p & ~15u) - 16 * (1 + hsh(seed, 6) % 40)) | ((hsh(seed, 7) & 1) << 28);
        M32(c + 0x24) = PK_LO + 0x3000 + 16 * (hsh(seed, 8) % 32);   /* tag pointer */
        M32(c + 0x2C) = hsh(seed, 9) & 0xFFF;                          /* byte cursor */
        memcpy(pkS, (void *)(uintptr_t)PK_LO, PK_SZ);
        u32 rv[2];
        for (int v = 0; v < 2; v++) {
            memcpy((void *)(uintptr_t)PK_LO, pkS, PK_SZ);
            ntr = 0; ncall = 0; h_sp = 0;
            rv[v] = v ? __wrap_func_00537B60(ctx, p) : func_00537B60(ctx, p, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            if (!v) { memcpy(pkA, (void *)(uintptr_t)PK_LO, PK_SZ); memcpy(trA, tr, ntr * 4); ntrA = ntr; }
        }
        n_++;
        if ((rv[0] != rv[1] || memcmp(pkA, (void *)(uintptr_t)PK_LO, PK_SZ) || ntrA != ntr || memcmp(trA, tr, ntr * 4)) && bad++ < 6) {
            u32 off = 0; while (off < PK_SZ && pkA[off] == ((u8 *)(uintptr_t)PK_LO)[off]) off++;
            printf("537B60 MISMATCH seed %u: v0 %08x/%08x trace %u/%u, mem diff at %08x\n", seed, rv[0], rv[1], ntrA, ntr, PK_LO + off);
        }
    }
    printf("func_00537B60: %ld closes, %ld mismatches\n", n_, bad);
    return bad != 0;
}

/* ---- func_00525A30 GS point packet (translated) vs native: mode 0 / 1 / other, n -1..24, both packet layouts
 * (D_00873DB0), z of every sign / NaN / denormal / huge (division and no-division flag), points / scales / camera
 * block of special floats and values around 2^31 / 2^32 (the unsigned conversion split). func_00536A40 is a recording
 * stub copying the camera block. Compared: the packet area, the D_00873Cxx-Dxx globals, trace, v0 ---- */
extern "C" {
u32 func_00525A30(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 __wrap_func_00525A30(u32, u32, u32, f32);
u32 func_00536A40(u32 a0) { T(0x6A40); memcpy((void *)(uintptr_t)a0, (void *)(uintptr_t)0x008A4330u, 32); return hsh(++ncall, 7); }
}
static u32 gp_f(u32 g) {
    static const u32 sp[16] = {0x4F000000u, 0x4EFFFFFFu, 0x4F32D05Eu, 0x4F9502F9u, 0xCF32D05Eu, 0x7FC00000u, 0x7F800000u, 0xFF800000u,
                               0x00000001u, 0x80000001u, 0x4F7FFFFFu, 0x4F800000u, 0x3F000000u, 0xC3800000u, 0x447A0000u, 0x80000000u};
    if ((g & 7) == 1) return sp[(g >> 3) & 15];
    return hk_f(g >> 1);
}
#define GPT_LO 0x00EC0000u
#define GPT_SZ 0x00002000u
static u8 gpS[GPT_SZ], gpA[GPT_SZ], ggS[0x300], ggA[0x300];
int test_gp(void) {
    long bad = 0, n_ = 0;
    for (u32 seed = 1; seed <= 60000; seed++) {
        seedv = seed * 0x9E3779B97F4A7C15ull;
        for (u32 k = 0; k < GPT_SZ; k += 4) M32(GPT_LO + k) = (hsh(seed, 50) & 1) ? gp_f(hsh(seed, k)) : hsh(seed, k);
        for (u32 k = 0; k < 0x300; k += 4) M32(0x00873C00u + k) = hsh(seed, 9000 + k);
        for (u32 k = 0; k < 16; k += 4) M32(0x0089C7B0u + k) = gp_f(hsh(seed, 8000 + k));
        for (u32 k = 0; k < 32; k += 4) M32(0x008A4330u + k) = gp_f(hsh(seed, 8100 + k));
        const u32 ms = hsh(seed, 1) % 8, mode = ms < 3 ? 1 : ms < 6 ? 0 : ms == 6 ? 2 : 0xFFFFFFFFu;
        const int32_t n = (int32_t)(hsh(seed, 2) % 27) - 2;
        const u32 pts = GPT_LO + 4 * (hsh(seed, 3) % 8), pk = GPT_LO + 0x800 + 16 * (hsh(seed, 4) % 4);
        M32(0x00873DD0u) = pk; M32(0x00873DB0u) = (hsh(seed, 5) & 1) ? 1 : hsh(seed, 6) & 3;
        M32(0x00873CD0u) = (hsh(seed, 7) & 3) ? 0 : 1;
        const u32 zb = gp_f(hsh(seed, 8)) ^ ((hsh(seed, 9) & 1) << 31); f32 z; memcpy(&z, &zb, 4);
        memcpy(gpS, (void *)(uintptr_t)GPT_LO, GPT_SZ); memcpy(ggS, (void *)(uintptr_t)0x00873C00u, 0x300);
        u32 rv[2];
        for (int v = 0; v < 2; v++) {
            memcpy((void *)(uintptr_t)GPT_LO, gpS, GPT_SZ); memcpy((void *)(uintptr_t)0x00873C00u, ggS, 0x300);
            ntr = 0; ncall = 0; h_sp = 0;
            rv[v] = v ? __wrap_func_00525A30(mode, pts, (u32)n, z) : func_00525A30(mode, pts, (u32)n, 0x1111u, 0, 0, 0, 0, z, 0, 0, 0, 0, 0, 0, 0);
            if (!v) { memcpy(gpA, (void *)(uintptr_t)GPT_LO, GPT_SZ); memcpy(ggA, (void *)(uintptr_t)0x00873C00u, 0x300); memcpy(trA, tr, ntr * 4); ntrA = ntr; }
        }
        n_++;
        if ((rv[0] != rv[1] || memcmp(gpA, (void *)(uintptr_t)GPT_LO, GPT_SZ) || memcmp(ggA, (void *)(uintptr_t)0x00873C00u, 0x300) || ntrA != ntr ||
             memcmp(trA, tr, ntr * 4)) && bad++ < 6) {
            u32 off = 0; while (off < GPT_SZ && gpA[off] == ((u8 *)(uintptr_t)GPT_LO)[off]) off++;
            u32 go = 0; while (go < 0x300 && ggA[go] == ((u8 *)(uintptr_t)0x00873C00u)[go]) go++;
            printf("525A30 MISMATCH seed %u (mode %x n %d z %08x): v0 %08x/%08x trace %u/%u, mem diff at %08x (%08x/%08x), globals diff at %08x\n", seed,
                   mode, n, zb, rv[0], rv[1], ntrA, ntr, GPT_LO + off, off < GPT_SZ ? *(u32 *)(gpA + (off & ~3u)) : 0,
                   off < GPT_SZ ? M32(GPT_LO + (off & ~3u)) : 0, 0x00873C00u + go);
        }
    }
    printf("func_00525A30: %ld packets, %ld mismatches\n", n_, bad);
    return bad != 0;
}

/* ---- CIdPostOffice switch-box update func_00363200 (+ 363560 / 3636C0 / 3634A0 / 3634E0 / 363520, translated
 * originals) vs native: 0-40 boxes (and 260 on two ids: the s8 counter wraps), positions inside / near / outside the
 * spheres and boxes, rotations, negative extents, t+0x20 0 / 1 / 2, office 0 / set; the notify stub records (office,
 * flag, id) and flips bits of the set (the native must re-read it). Finite data with |h| normal: the original's NaN
 * compare and EE division differ from the decomp build only on NaN / zero extents, checked against a transcription of
 * the decomp 363560 (degenerate boxes). Compared: memory, trace, return. 1F9760: overlapping copies ---- */
extern "C" {
u32 func_00363200(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
int32_t __wrap_func_00363200(u32, u32, u32);
u32 __wrap_func_00363030(u32, u32, u32);
u32 __real_func_00363030(u32, u32, u32) { return 0; }   /* the setup itself: the harness writes the table */
u32 func_001F9760(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
void __wrap_func_001F9760(u32, u32);
}
static u32 po_t;
static void po_notify(u32 b, u32 f, u32 i) {
    T(0x39D0); T(b); T(f); T(i);
    const u32 h = hsh(++ncall, i);
    if ((h & 7) == 0) M32(po_t + 0xC + 4 * ((h >> 3) & 3)) ^= 1u << ((h >> 5) & 31);
}
extern "C" {
void CIdPostOffice_NotifySwitchId(u32 b, int32_t f, int32_t i) { po_notify(b, (u32)f, (u32)i); }
u32 func_003639D0(u32 b, u32 f, u32 i) { po_notify(b, f, i); return 0; }
void func_00363490(u32 t) { T(0x3490); T(t); }
u32 func_0067ECC8(u32 a0, u32 a1, u32 a2) { memset((void *)(uintptr_t)a0, (int)a1, a2); return a0; }
}
#define PO_LO 0x00ED0000u
#define PO_SZ 0x00010000u
static u8 poS[PO_SZ], poA[PO_SZ];
static f32 po_u(u32 h) { return (f32)(int32_t)(h >> 8) / 8388608.0f; }   /* [-1, 1) */
static void po_put(u32 a, f32 f) { memcpy((void *)(uintptr_t)a, &f, 4); }
static f32 po_get(u32 a) { f32 f; memcpy(&f, (void *)(uintptr_t)a, 4); return f; }
/* decomp src/gameplay/t92_func_00363560.cpp + s32_func_003636C0.cpp, transcribed with explicit offsets */
static int32_t po_ref_box(u32 e, u32 p, u32 out) {
    const f32 dx = po_get(e + 8) - po_get(p), dy = po_get(e + 0xC) - po_get(p + 4), dz = po_get(e + 0x10) - po_get(p + 8);
    if (dx * dx + dy * dy + dz * dz > po_get(e + 0x14)) return 0;
    f32 l[3];
    for (int k = 0; k < 3; k++)
        l[k] = po_get(e + 0x58 + 4 * k) + (po_get(e + 0x28 + 4 * k) * po_get(p) + po_get(e + 0x38 + 4 * k) * po_get(p + 4) + po_get(e + 0x48 + 4 * k) * po_get(p + 8));
    const f32 hx = po_get(e + 0x18);
    if (l[0] < -hx || hx < l[0]) return 0;
    if (l[1] < -po_get(e + 0x1C) || po_get(e + 0x1C) < l[1]) return 0;
    if (l[2] < -po_get(e + 0x20) || po_get(e + 0x20) < l[2]) return 0;
    const f32 t = (l[0] + hx) / (2.0f * hx);
    po_put(out, t);
    if (t < 0.0f) po_put(out, 0.0f); else if (t > 1.0f) po_put(out, 1.0f);
    return 1;
}
static void po_box(u32 seed, u32 e, u32 k, u32 pos, int degen) {
    const u32 g = hsh(seed, 500 + k);
    for (u32 w = 0; w < 0x68; w += 4) M32(e + w) = hsh(seed, 0x10000 + 0x100 * k + w);
    *(volatile uint16_t *)(uintptr_t)(e + 2) = (uint16_t)(g & 0x7F);
    const f32 sc = (g & 0x100) ? 0.5f : 4.0f;
    for (int c = 0; c < 3; c++) po_put(e + 8 + 4 * c, po_get(pos + 4 * c) + sc * po_u(hsh(seed, 600 + 8 * k + c)));
    po_put(e + 0x14, (g & 0x200) ? 1e9f : 8.0f * (1.0f + po_u(hsh(seed, 700 + k))));
    for (int r = 0; r < 3; r++)
        for (int c = 0; c < 3; c++) po_put(e + 0x28 + 0x10 * r + 4 * c, (g & 0x400) ? (r == c ? 1.0f : 0.0f) : po_u(hsh(seed, 800 + 16 * k + 4 * r + c)));
    for (int c = 0; c < 3; c++) po_put(e + 0x58 + 4 * c, 2.0f * po_u(hsh(seed, 900 + 8 * k + c)));
    for (int c = 0; c < 3; c++) {
        f32 h = 0.05f + 3.0f * (1.0f + po_u(hsh(seed, 1000 + 8 * k + c)));
        if ((hsh(seed, 1100 + 8 * k + c) & 15) == 0) h = -h;
        po_put(e + 0x18 + 4 * c, h);
    }
    if (degen) {
        const u32 d = hsh(seed, 1200 + k) % 4;
        if (d == 0) po_put(e + 0x18, 0.0f);
        else if (d == 1) M32(e + 0x18) = 0x00000001u;
        else if (d == 2) M32(e + 8 + 4 * (hsh(seed, 1300 + k) % 3)) = 0x7FC00000u;
        else M32(e + 0x58) = 0x7FC00000u;
    }
}
/* a point that walks through a stage's boxes, two tables over one box array as in the stage display: every call against the original on its own copy
 * of the memory. Steps of 0 to 12, jumps, both tables at one point or at two, t+0x20 changed, the pairs cleared as 0x3631C0 does, boxes exchanged by
 * a new setup, boxes close together (too many for the list), NaN and infinite points */
static u8 poB[PO_SZ];
static long test_po_walk(long *calls, long *hits) {
    long bad = 0;
    for (u32 seed = 1; seed <= 250; seed++) {
        const u32 T0 = PO_LO, H = PO_LO + 0x50, pos = PO_LO + 0x80, E = PO_LO + 0x100, Q0 = PO_LO + 0x8000, b = PO_LO + 0xF000;
        static const int32_t ns[4] = { 6, 60, 150, 300 };
        const int32_t n = ns[hsh(seed, 1) & 3];
        const int dense = (hsh(seed, 2) & 7) == 0;
        seedv = seed * 0xA0761D6478BD642Full;
        memset((void *)(uintptr_t)PO_LO, 0, PO_SZ);
        f32 p[3] = { -500.0f, 0, 0 };
        auto boxes = [&](u32 g) {
            for (int32_t k = 0; k < n; k++) {
                const u32 e = E + 0x68 * k; const f32 sc = dense ? 30.0f : 60.0f, rad = 11.0f + 9.0f * po_u(hsh(g, 100 + k));
                const f32 c[3] = { dense ? p[0] + sc * po_u(hsh(g, 400 + k)) : 600.0f * po_u(hsh(g, 400 + k)), sc * 0.3f * po_u(hsh(g, 800 + k)), sc * 0.3f * po_u(hsh(g, 1200 + k)) };
                memset((void *)(uintptr_t)e, 0, 0x68);
                *(volatile uint16_t *)(uintptr_t)(e + 2) = (uint16_t)(hsh(g, 1600 + k) & 0x3F);
                po_put(e + 0x14, (hsh(g, 1700 + k) & 31) == 0 ? -1.0f : rad * rad);
                for (int r = 0; r < 3; r++) { po_put(e + 8 + 4 * r, c[r]); po_put(e + 0x28 + 0x14 * r, 1.0f); po_put(e + 0x58 + 4 * r, -c[r]); po_put(e + 0x18 + 4 * r, rad * 0.8f); }
            }
        };
        boxes(seed);
        for (u32 j = 0; j < 2; j++) { M32(T0 + 0x24 * j + 4) = H; M32(T0 + 0x24 * j + 8) = E; M32(T0 + 0x24 * j + 0x1C) = Q0 + 0x1000 * j; }
        M32(H + 8) = (u32)n;
        __wrap_func_00363030(T0, H, 0);
        memcpy(poA, (void *)(uintptr_t)PO_LO, PO_SZ); memcpy(poB, poA, PO_SZ);
        for (u32 st = 0; st < 120; st++) {
            const u32 g = hsh(seed * 131 + 7, st), op = g % 100, j = (g >> 8) & 1, t = T0 + 0x24 * j;
            const f32 step = (f32)((g >> 12) & 15) * 0.8f;
            p[0] += step; p[1] = p[1] * 0.9f + 3.0f * po_u(hsh(g, 1)); p[2] = p[2] * 0.9f + 3.0f * po_u(hsh(g, 2));
            if (op < 3) p[0] = 600.0f * po_u(hsh(g, 3));
            f32 at[3] = { p[0], p[1], p[2] };
            if (op >= 3 && op < 13) at[1] += 40.0f * po_u(hsh(g, 4));
            if (op == 14) { const u32 w = (g >> 20) & 1 ? 0x7FC00000u : 0x7F800000u; memcpy(&at[(g >> 21) % 3], &w, 4); }
            const u32 mode = op == 15 || op == 16 ? hsh(g, 5) % 3 : 99, clr = op >= 20 && op < 30, neu = op == 31;
            u32 rv[2];
            po_t = t;
            for (int v = 0; v < 2; v++) {
                u8 *const img = v ? poB : poA;
                memcpy((void *)(uintptr_t)PO_LO, img, PO_SZ);
                if (neu) { boxes(g); if (v) __wrap_func_00363030(t, H, 0); }
                for (int c = 0; c < 3; c++) po_put(pos + 4 * c, at[c]);
                if (mode != 99) M32(t + 0x20) = mode;
                if (clr) for (int32_t k = 0; k < n; k++) M32(Q0 + 0x1000 * j + 8 * k) = 0;
                ntr = 0; ncall = 0; h_sp = 0;
                rv[v] = v ? (u32)__wrap_func_00363200(t, pos, b) : func_00363200(t, pos, b, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                memcpy(img, (void *)(uintptr_t)PO_LO, PO_SZ);
                if (!v) { memcpy(trA, tr, ntr * 4); ntrA = ntr; }
            }
            ++*calls;
            if (at[0] != at[0] || at[1] != at[1] || at[2] != at[2]) {      /* NaN: the decomp build's compare, box by box; the list stays for the next calls */
                long d = 0;
                if (M32(t + 0x20) == 0) for (int32_t k = 0; k < n; k++) d += M32(Q0 + 0x1000 * j + 8 * k) != (u32)po_ref_box(E + 0x68 * k, pos, PO_LO + 0xF800);
                if (d) { if (bad++ < 6) printf("363200 WALK MISMATCH seed %u call %u: NaN point, %ld boxes\n", seed, st, d); break; }
                memcpy(poA, poB, PO_SZ);
                continue;
            }
            *hits += rv[0];
            if (rv[0] != rv[1] || memcmp(poA, poB, PO_SZ) || ntrA != ntr || memcmp(trA, tr, ntr * 4)) {
                if (bad++ < 6) printf("363200 WALK MISMATCH seed %u call %u (n %d, op %u): r %u/%u trace %u/%u\n", seed, st, n, op, rv[0], rv[1], ntrA, ntr);
                break;
            }
        }
    }
    return bad;
}
int test_po(void) {
    long bad = 0, n_ = 0, hits = 0, calls = 0;
    for (u32 seed = 1; seed <= 40000; seed++) {
        seedv = seed * 0xA0761D6478BD642Full;
        memset((void *)(uintptr_t)PO_LO, 0, PO_SZ);
        const u32 t = PO_LO, H = PO_LO + 0x40, pos = PO_LO + 0x80, E = PO_LO + 0x100, Q = PO_LO + 0xC000, b = (hsh(seed, 1) & 3) ? PO_LO + 0xF000 : 0;
        const int big = (hsh(seed, 2) % 50) == 0;
        const int32_t n = big ? 260 : (int32_t)(hsh(seed, 3) % 43) - 2;
        M32(t + 4) = H; M32(t + 8) = E; M32(t + 0x1C) = Q; M32(H + 8) = (u32)n;
        for (u32 w = 0; w < 16; w += 4) M32(t + 0xC + w) = hsh(seed, 60 + w) & 1 ? 0 : hsh(seed, 4 + w);   /* half the groups clear, as in the game */
        M32(t + 0x20) = hsh(seed, 30) % 3;
        for (int c = 0; c < 3; c++) po_put(pos + 4 * c, 4.0f * po_u(hsh(seed, 40 + c)));
        for (int32_t k = 0; k < n; k++) {
            po_box(seed, E + 0x68 * k, k, pos, 0);
            if (big) *(volatile uint16_t *)(uintptr_t)(E + 0x68 * k + 2) = (uint16_t)(5 + (k & 1));
            M32(Q + 8 * k) = hsh(seed, 0x20000 + k); M32(Q + 8 * k + 4) = hsh(seed, 0x30000 + k);
        }
        memcpy(poS, (void *)(uintptr_t)PO_LO, PO_SZ);
        u32 rv[2];
        po_t = t;
        for (int v = 0; v < 2; v++) {
            memcpy((void *)(uintptr_t)PO_LO, poS, PO_SZ);
            ntr = 0; ncall = 0; h_sp = 0;
            if (v) __wrap_func_00363030(t, H, 0);
            rv[v] = v ? (u32)__wrap_func_00363200(t, pos, b) : func_00363200(t, pos, b, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
            if (!v) { memcpy(poA, (void *)(uintptr_t)PO_LO, PO_SZ); memcpy(trA, tr, ntr * 4); ntrA = ntr; }
        }
        n_++; hits += rv[0]; calls += ncall;
        if ((rv[0] != rv[1] || memcmp(poA, (void *)(uintptr_t)PO_LO, PO_SZ) || ntrA != ntr || memcmp(trA, tr, ntr * 4)) && bad++ < 6) {
            u32 off = 0; while (off < PO_SZ && poA[off] == ((u8 *)(uintptr_t)PO_LO)[off]) off++;
            u32 k = 0; while (k < ntr && k < ntrA && trA[k] == tr[k]) k++;
            printf("363200 MISMATCH seed %u (n %d): r %u/%u trace %u/%u (first diff %u), mem diff at %08x\n", seed, n, rv[0], rv[1], ntrA, ntr, k, PO_LO + off);
        }
    }
    /* degenerate boxes (zero / denormal extent, NaN position or offset): the decomp build's semantics */
    long dg = 0;
    for (u32 seed = 1; seed <= 20000; seed++) {
        seedv = seed * 0x8EBC6AF09C88C6E3ull;
        memset((void *)(uintptr_t)PO_LO, 0, 0x400);
        const u32 t = PO_LO, H = PO_LO + 0x40, pos = PO_LO + 0x80, E = PO_LO + 0x100, Q = PO_LO + 0x200;
        M32(t + 4) = H; M32(t + 8) = E; M32(t + 0x1C) = Q; M32(H + 8) = 1; M32(t + 0x20) = 0;
        for (int c = 0; c < 3; c++) po_put(pos + 4 * c, (hsh(seed, 41) & 1) ? 0.0f : 4.0f * po_u(hsh(seed, 40 + c)));
        po_box(seed, E, 0, pos, 1);
        if (hsh(seed, 42) & 1) for (int c = 0; c < 3; c++) po_put(E + 8 + 4 * c, po_get(pos + 4 * c));
        if (hsh(seed, 43) & 1) for (int r = 0; r < 3; r++) for (int c = 0; c < 3; c++) po_put(E + 0x28 + 0x10 * r + 4 * c, r == c ? 1.0f : 0.0f);
        if (hsh(seed, 44) & 1) for (int c = 0; c < 3; c++) po_put(E + 0x58 + 4 * c, 0.0f);
        M32(Q) = 0x55555555u; M32(Q + 4) = 0x66666666u;
        const u32 ex = (u32)po_ref_box(E, pos, PO_LO + 0x300), exq = M32(PO_LO + 0x300);
        ntr = 0; ncall = 0; po_t = t;
        __wrap_func_00363030(t, H, 0);
        __wrap_func_00363200(t, pos, 0);
        dg += ex;
        if ((M32(Q) != ex || M32(Q + 4) != (ex ? exq : 0x66666666u)) && bad++ < 12)
            printf("363200 DEGENERATE MISMATCH seed %u: hit %u/%u out %08x/%08x\n", seed, ex, M32(Q), exq, M32(Q + 4));
    }
    /* 1F9760: every overlap of a 3-word copy */
    long cp = 0;
    for (u32 seed = 1; seed <= 20000; seed++) {
        seedv = seed * 0xE7037ED1A0B428DBull;
        for (u32 w = 0; w < 0x40; w += 4) M32(PO_LO + w) = hsh(seed, w);
        const u32 s = PO_LO + 0x10, d = PO_LO + 0x10 + 4 * (int32_t)((hsh(seed, 99) % 9) - 4);
        memcpy(poS, (void *)(uintptr_t)PO_LO, 0x40);
        func_001F9760(d, s, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        memcpy(poA, (void *)(uintptr_t)PO_LO, 0x40);
        memcpy((void *)(uintptr_t)PO_LO, poS, 0x40);
        __wrap_func_001F9760(d, s);
        cp++;
        if (memcmp(poA, (void *)(uintptr_t)PO_LO, 0x40) && bad++ < 12) printf("1F9760 MISMATCH seed %u (d - s %d)\n", seed, (int)(d - s));
    }
    long wc = 0, wh = 0, wb = test_po_walk(&wc, &wh); bad += wb;
    printf("func_00363200 walk: %ld calls (%ld switches on), %ld mismatches\n", wc, wh, wb);
    printf("func_00363200: %ld updates (%ld switches on, %ld notifies), %ld degenerate (%ld hits); func_001F9760: %ld copies; %ld mismatches\n", n_, hits,
           calls, 20000L, dg, cp, bad);
    return bad != 0;
}

/* ---- func_00587280 ray hit path (translated, with the translated 1F3360 / 1F3260 / 1EF830 chain) vs native: the
 * game's CCollisionFilter (slot 0x1F3360, key table pairs incl. key 1) or another filter (recording stub writing the
 * hkBool), shape 0 / set, handle offset +-, rays of random / special floats, the castRay stub recording its arguments
 * and the stored ray (this+0x20..0x40) and writing the out fraction. The translation's resolve of 0x1F3360 (skipped
 * natively by design) is dropped from its trace. Compared: memory, trace, f0 bits ---- */
extern "C" {
f32 func_00587280(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
f32 __wrap_func_00587280(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
}
static u32 s_rf(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32, f32, f32, f32, f32, f32, f32 f19) {
    T(0x4F17); T(a1); T(a2); T(a3); T(t0); T(t1); T(t2); T(t3); T(fbits(f12)); T(fbits(f19));
    const u32 h = hsh(++ncall, a2);
    *(volatile u8 *)(uintptr_t)a0 = (u8)((h & 3) ? (h >> 8) : 0);
    return h;
}
static u32 s_rc(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32 f12, f32, f32, f32, f32, f32, f32, f32 f19) {
    T(0xCA57); T(a0); T(a1); T(a2); T(a3); T(t0); T(t1); T(t2); T(t3); T(fbits(f12)); T(fbits(f19));
    for (u32 k = 0; k < 0x24; k += 4) T(M32(a1 + k));
    const u32 h = hsh(++ncall, a3);
    if (h & 1) M32(a3 + 4) = h;
    return h;
}
#define RC_LO 0x00EE0000u
#define RC_SZ 0x00004000u
static u8 rcS[RC_SZ], rcA[RC_SZ];
int test_rc(void) {
    long bad = 0, n_ = 0, hits = 0;
    const u32 n = 16;
    M32(KT_TABLE) = KT_OBJ; M32(KT_OBJ + 4) = n; M32(KT_OBJ + 8) = KT_DATA;
    for (u32 seed = 1; seed <= 40000; seed++) {
        seedv = seed * 0xC2B2AE3D27D4EB4Full;
        if ((seed & 255) == 1)
            for (u32 i = 0; i < (n + 4) * 8; i++) { const u32 h = hsh(seed, 100 + i); M32(KT_DATA + 4 * i) = (h & 3) ? 0 : 1u << (h >> 27); }
        for (u32 k = 0; k < RC_SZ; k += 4) M32(RC_LO + k) = (hsh(seed, 50) & 1) ? hk_f(hsh(seed, k)) : (u32)(int32_t)(hsh(seed, k) % 9) * 0x3F000000u;
        const u32 th = RC_LO, hd = RC_LO + 0x400, flt = RC_LO + 0x800, sh = RC_LO + 0x900, tf = RC_LO + 0xA00, rays = RC_LO + 0xC00, outs = RC_LO + 0x1000;
        const u32 i = hsh(seed, 1) % 8;
        const int8_t off = (int8_t)(16 * (int32_t)(hsh(seed, 2) % 5) - 32);
        const u32 c = hd + 0x40 + (int32_t)off;
        *(volatile u8 *)(uintptr_t)(hd + 0x45) = 0;   /* keep the handle's own offset byte apart from c's fields */
        M32(hd + 0x40 + 4) = (M32(hd + 0x44) & 0xFFFF00FFu) | ((u32)(u8)off << 8);
        M32(th + 4) = rays; M32(th + 8) = flt + 0x14 * ((hsh(seed, 3) & 1) ? 1 : 0); M32(th + 0xC) = outs; M32(th + 0x10) = 16 + 4 * (hsh(seed, 4) % 4);
        const u32 fo = M32(th + 8);
        M32(fo) = flt + 0x40;
        M32(flt + 0x40 + 0xC) = (hsh(seed, 5) % 3) ? (seed & 3 ? LK(func_001F3360) : 0x001F3360u) : 0x00100074u;
        M32(c) = (hsh(seed, 6) % 6) ? sh : 0;
        M32(sh) = sh + 0x40; M32(sh + 0x40 + 0x18) = 0x00100078u;
        M32(c + 8) = tf; M32(c + 0x1C) = hsh(seed, 7) % n;
        M32(rays + 48 * i + 0x24) = hsh(seed, 8) % n;
        memcpy(rcS, (void *)(uintptr_t)RC_LO, RC_SZ);
        u32 rv[2];
        const f32 fa = 1.5f, fb = -2.25f;
        for (int v = 0; v < 2; v++) {
            memcpy((void *)(uintptr_t)RC_LO, rcS, RC_SZ);
            ntr = 0; ncall = 0; h_sp = 0; native_ = v;
            rv[v] = fbits((v ? __wrap_func_00587280 : func_00587280)(th, hd + 0x40, i, 0x3333u, 0x4444u, 0x5555u, 0x6666u, 0x7777u, fa, 0, 0, 0, 0, 0, 0, fb));
            if (!v) {
                memcpy(rcA, (void *)(uintptr_t)RC_LO, RC_SZ);
                ntrA = 0;
                for (u32 k = 0; k < ntr;) {   /* drop the translation's resolve of the CCollisionFilter thunk */
                    if (tr[k] == 0x5E570000u && k + 1 < ntr && (tr[k + 1] == 0x001F3360u || tr[k + 1] == LK(func_001F3360))) { k += 5; continue; }
                    trA[ntrA++] = tr[k++];
                }
            }
        }
        n_++; hits += ncall;
        if ((rv[0] != rv[1] || memcmp(rcA, (void *)(uintptr_t)RC_LO, RC_SZ) || ntrA != ntr || memcmp(trA, tr, ntr * 4)) && bad++ < 6) {
            u32 o = 0; while (o < RC_SZ && rcA[o] == ((u8 *)(uintptr_t)RC_LO)[o]) o++;
            u32 k = 0; while (k < ntr && k < ntrA && trA[k] == tr[k]) k++;
            printf("587280 MISMATCH seed %u: f0 %08x/%08x trace %u/%u (first diff %u), mem diff at %08x\n", seed, rv[0], rv[1], ntrA, ntr, k, RC_LO + o);
        }
    }
    native_ = 0;
    printf("func_00587280: %ld candidates (%ld stub calls), %ld mismatches; filter calls of the original %ld, native %ld\n", n_, hits, bad, tr_flt, ool_flt);
    return bad != 0 || ool_flt || tr_flt < 1000;
}

/* ---- func_00611EC0 hkp3AxisSweep::castRay (translated) vs native: 0-40 objects with random quantised AABBs on three
 * sorted endpoint lists (sentinel object 0 at both ends), 1-3 rays from a common from point (inside / outside the
 * quantised range, axis-parallel components, negative directions), skip-flag handles, the input's own axis lists or
 * the sweep's, a frame allocator that has room / overflows (vtable +0x1C) / empties a block (+0x20); collectors return
 * fractions above / below the current one and NaN. Stubs record (collector, handle, ray, f12, f19), the allocator
 * calls' arguments. Compared: memory, trace, v0 ---- */
extern "C" {
u32 func_00611EC0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 __wrap_func_00611EC0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
extern u32 dc_sw_key;
}
#define SWT_LO 0x00F00000u
#define SWT_SZ 0x00040000u
static f32 s_swc(u32 a0, u32 a1, u32 a2, u32, u32, u32, u32, u32, f32 f12, f32, f32, f32, f32, f32, f32, f32 f19) {
    T(0x5C0C); T(a0); T(a1); T(a2); (void)f12; (void)f19;   /* (the native passes no float arguments on) */
    const u32 h = hsh(++ncall, a1 ^ (a2 << 8));
    if ((h & 31) == 0) { const u32 u = 0x7FC00000u; f32 f; memcpy(&f, &u, 4); return f; }
    return (f32)(h >> 8 & 0xFFFF) / 34000.0f;   /* < 2: a fraction >= 2 after a NaN never ends the DDA (original too) */
}
static u32 s_sal(u32 a0, u32 a1, u32 a2, u32 a3, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {
    T(0xA110); T(a0); T(a1); T(a2); T(a3);
    return SWT_LO + 0x38000u + 0x1000u * (++ncall & 3);
}
static u32 s_sfr(u32 a0, u32 a1, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {
    T(0xF4EE); T(a0); T(a1); return hsh(++ncall, a1);
}
static u8 axS[SWT_SZ], axA[SWT_SZ];
static void sw_put(u32 a, f32 f) { memcpy((void *)(uintptr_t)a, &f, 4); }
/* whole ray: the shape's cast (the ray in its space by value: the caster is on either's stack) and another filter */
static u32 s_wrc(u32 a0, u32 a1, u32 a2, u32 a3, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {
    T(0x3CA5); T(a0); T(a2); T(a3);
    for (u32 k = 0; k < 0x28; k += 4) T(M32(a1 + k));
    const u32 h = hsh(++ncall, a2);
    f32 cur; memcpy(&cur, (void *)(uintptr_t)(a3 + 4), 4);
    if (h & 1) { cur *= (f32)(h >> 8 & 0xFF) / 256.0f; memcpy((void *)(uintptr_t)(a3 + 4), &cur, 4); }
    return h;
}
static u32 s_wrf(u32 a0, u32 a1, u32 a2, u32 a3, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {
    T(0x3CF1); T(a1); T(a2); T(a3);
    const u32 h = hsh(++ncall, a3);
    *(volatile u8 *)(uintptr_t)a0 = (u8)((h & 3) ? (h >> 8) : 0);
    return h;
}
extern "C" u32 func_005F37A0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
extern "C" u32 __wrap_func_005F37A0(u32, u32, u32);
/* 0x5F37A0 (world, ray, results) down to the shape casts, on test_sw3's lists: 0x587470, 0x611EC0, 0x587280, 0x1F3360 */
static long wr_n, wr_c;
static int wr_cast(u32 seed, u32 sw, u32 N, u32 A) {
    const u32 world = SWT_LO + 0x500, ray = SWT_LO + 0x580, res = SWT_LO + 0x5C0, sh = SWT_LO + 0x600, tf = SWT_LO + 0x700, flt = SWT_LO + 0x780, bvt = SWT_LO + 0x800;
    const u32 n = 16;
    noresolve_ = 1;
    M32(KT_TABLE) = KT_OBJ; M32(KT_OBJ + 4) = n; M32(KT_OBJ + 8) = KT_DATA;
    for (u32 i = 0; i < n * 8; i++) { const u32 h = hsh(seed, 1100 + i); M32(KT_DATA + 4 * i) = (h & 7) ? 0 : 1u << (h >> 27); }
    M32(0x00872F68u) = SWT_LO + 0x880;   /* debug timers: no room */
    M32(0x0085F0A0u + 0xC) = (seed & 1) ? LK(func_00587280) : 0x00587280u;
    M32(sw) = bvt; M32(bvt + 0x5C) = (seed & 2) ? LK(func_00611EC0) : 0x00611EC0u;
    M32(world + 0x54) = sw; M32(world + 0x70) = flt;
    M32(flt + 0x14) = flt + 0x40; M32(flt + 0x40 + 0xC) = hsh(seed, 1000) % 8 ? (seed & 4 ? LK(func_001F3360) : 0x001F3360u) : 0x0010006Cu;
    M32(sh) = sh + 0x40; M32(sh + 0x40 + 0x18) = 0x00100068u;
    for (u32 k = 0; k < 15; k++) sw_put(tf + 4 * k, (f32)(int32_t)(hsh(seed, 1010 + k) % 2001 - 1000) / 777.0f);
    for (u32 o = 0; o <= N; o++) {
        const u32 h = SWT_LO + 0x20000 + 0x40 * o, off = 8 + 4 * (hsh(seed, 1300 + o) % 3), c = h + off;
        *(volatile u8 *)(uintptr_t)(h + 5) = (u8)off;
        M32(c) = hsh(seed, 1400 + o) % 6 ? sh : 0; M32(c + 8) = tf; M32(c + 0x1C) = hsh(seed, 1500 + o) % n;
    }
    memcpy((void *)(uintptr_t)ray, (void *)(uintptr_t)(SWT_LO + 0x200), 16);   /* from: test_sw3's */
    for (int k = 0; k < 4; k++) { const u32 g = hsh(seed, 30 + k); sw_put(ray + 0x10 + 4 * k, (g & 7) == 0 ? *(f32 *)(uintptr_t)(ray + 4 * k) : (f32)(g >> 8 & 0xFFFF) / 100.0f); }
    M32(ray + 0x20) = (seed & 8) ? 1 : 0; M32(ray + 0x24) = hsh(seed, 1001) % n;
    sw_put(res + 4, hsh(seed, 1002) % 4 ? 1.0f : 0.4f);
    memcpy(axS, (void *)(uintptr_t)SWT_LO, SWT_SZ);
    u32 rv[2];
    for (int v = 0; v < 2; v++) {
        memcpy((void *)(uintptr_t)SWT_LO, axS, SWT_SZ);
        ntr = 0; ncall = 0; h_sp = 0; native_ = v;
        rv[v] = v ? __wrap_func_005F37A0(world, ray, res) : func_005F37A0(world, ray, res, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        if (!v) { memcpy(axA, (void *)(uintptr_t)SWT_LO, SWT_SZ); memcpy(trA, tr, ntr * 4); ntrA = ntr; }
    }
    native_ = 0; noresolve_ = 0;
    wr_n++; wr_c += ncall;
    const u32 sz = (A + 0x20) & ~15u, at = hsh(seed, 23) % 6 == 0 && sz > 0x20 ? 0x39000u : 0x31000u;
    memset(axA + at, 0, sz); memset((void *)(uintptr_t)(SWT_LO + at), 0, sz);
    if (rv[0] == rv[1] && !memcmp(axA, (void *)(uintptr_t)SWT_LO, SWT_SZ) && ntrA == ntr && !memcmp(trA, tr, ntr * 4)) return 0;
    u32 o = 0; while (o < SWT_SZ && axA[o] == ((u8 *)(uintptr_t)SWT_LO)[o]) o++;
    u32 k = 0; while (k < ntr && k < ntrA && trA[k] == tr[k]) k++;
    static int shown; if (shown++ < 6) printf("5F37A0 MISMATCH seed %u: v0 %08x/%08x trace %u/%u (first diff %u: %08x/%08x), mem diff at %08x\n", seed, rv[0], rv[1], ntrA, ntr, k,
                                              k < ntrA ? trA[k] : 0, k < ntr ? tr[k] : 0, SWT_LO + o);
    return 1;
}
int test_sw3(void) {
    long bad = 0, n_ = 0, calls = 0, kept = 0; f32 lastf[3] = { 0, 0, 0 };
    for (u32 seed = 1; seed <= 30000; seed++) {
        seedv = seed * 0xD6E8FEB86659FD93ull;
        memset((void *)(uintptr_t)SWT_LO, 0, SWT_SZ);
        const u32 sw = SWT_LO, in = SWT_LO + 0x200, cols = SWT_LO + 0x300, objs = SWT_LO + 0x1000, lists = SWT_LO + 0x2000, al = SWT_LO + 0x30000;
        const u32 N = hsh(seed, 1) % 41, A = N + 1 + hsh(seed, 2) % 8;
        const f32 sc = 100.0f;
        for (int k = 0; k < 4; k++) { sw_put(sw + 0x40 + 4 * k, (hsh(seed, 3) & 1) ? 0.0f : 0.25f * (f32)(int32_t)(hsh(seed, 4 + k) % 9)); sw_put(sw + 0x60 + 4 * k, sc); }
        for (int k = 0; k < 4; k++) { sw_put(0x007792A0u + 4 * k, 65000.0f); sw_put(0x00826F00u + 4 * k, 0.0f); sw_put(0x00826ED0u + 4 * k, 65536.0f); }
        sw_put(sw + 0xDC, (hsh(seed, 9) & 3) ? 0.0f : 0.5f);
        M32(sw + 0xA0) = objs; M32(sw + 0xA4) = A;
        for (u32 o = 0; o <= N; o++) M32(objs + 16 * o + 0xC) = (SWT_LO + 0x20000 + 0x40 * o) | ((hsh(seed, 100 + o) & 7) == 0);
        /* endpoint lists: per axis 2N + 2 sorted {u16 value, u16 object}, sentinels {0, 0} / {0xFFFF, 0} */
        for (u32 k = 0; k < 3; k++) {
            const u32 d = lists + 0x400 * k, n = 2 * N + 2;
            u32 v[90], id[90];
            v[0] = 0; id[0] = 0;
            for (u32 o = 1; o <= N; o++) {
                u32 lo = 1 + hsh(seed, 200 + 8 * o + k) % 64000, hi = lo + hsh(seed, 300 + 8 * o + k) % ((seed & 1) ? 9000 : 40000);
                if (hi > 65000) hi = 65000;
                if (hsh(seed, 400 + o) % 5 == 0) hi = lo;
                v[2 * o - 1] = lo; id[2 * o - 1] = o; v[2 * o] = hi; id[2 * o] = o;
            }
            v[n - 1] = 0xFFFF; id[n - 1] = 0;
            for (u32 i = 1; i + 1 < n; i++)   /* insertion sort of the inner endpoints */
                for (u32 j = i; j > 1 && v[j - 1] > v[j]; j--) { u32 t = v[j]; v[j] = v[j - 1]; v[j - 1] = t; t = id[j]; id[j] = id[j - 1]; id[j - 1] = t; }
            for (u32 i = 0; i < n; i++) M32(d + 4 * i) = v[i] | id[i] << 16;
            M32(sw + 0xAC + 12 * k) = d; M32(sw + 0xAC + 12 * k + 4) = n;
            M32(lists + 0x1000 + 12 * k) = d; M32(lists + 0x1000 + 12 * k + 4) = n;
        }
        dc_sw_key = 0;   /* new lists */
        for (u32 cast = 0; cast < 4; cast++) {   /* the later ones on the same lists: the start marks kept from the last cast */
        const u32 wseed = seed; const u32 seed = wseed + cast * 1000003u;
        const u32 nr = hsh(seed, 10) % 4;
        for (int k = 0; k < 4; k++) sw_put(in + 4 * k, (hsh(seed, 11) % 7 == 0) ? 700.0f * (f32)(int32_t)(hsh(seed, 12 + k) % 3) - 20.0f : (f32)(hsh(seed, 16 + k) % 65000) / sc);
        if (cast && (hsh(seed, 24) & 3)) for (int k = 0; k < 3; k++) sw_put(in + 4 * k, lastf[k] + ((f32)(hsh(seed, 25 + k) % 4001) - 2000.0f) / sc);   /* near the last one */
        for (int k = 0; k < 3; k++) lastf[k] = *(f32 *)(uintptr_t)(in + 4 * k);
        M32(in + 0x10) = nr; M32(in + 0x14) = SWT_LO + 0x400 + 4 * (hsh(seed, 20) % 4); M32(in + 0x18) = 32;
        M32(in + 0x1C) = (hsh(seed, 21) & 3) ? 0 : lists + 0x1000;
        for (u32 r = 0; r < nr; r++)
            for (int k = 0; k < 4; k++) {
                const u32 g = hsh(seed, 30 + 4 * r + k);
                f32 t = (g & 7) == 0 ? *(f32 *)(uintptr_t)(in + 4 * k) : (f32)(g >> 8 & 0xFFFF) / sc;
                sw_put(((SWT_LO + 0x400 + 4 * (hsh(seed, 20) % 4) + 32 * r) & ~15u) + 4 * k, t);
            }
        const u32 cst = 16 + 16 * (hsh(seed, 22) % 2);
        for (u32 r = 0; r < 4; r++) { M32(cols + cst * r) = cols + 0xC0; }
        M32(cols + 0xC0 + 0xC) = 0x00100084u;
        M32(0x00872F58u) = al; M32(al) = al + 0x40; M32(al + 0x40 + 0x1C) = 0x00100088u; M32(al + 0x40 + 0x20) = 0x0010008Cu;
        const u32 ar = SWT_LO + 0x31000, g = hsh(seed, 23) % 6;
        M32(al + 0xC) = ar; M32(al + 0x14) = g == 1 ? ar : SWT_LO + 0x30F00; M32(al + 0x18) = g == 0 ? ar + 0x20 : ar + 0x4000;
        memcpy(axS, (void *)(uintptr_t)SWT_LO, SWT_SZ);
        u32 rv[2];
        for (int v = 0; v < 2; v++) {
            memcpy((void *)(uintptr_t)SWT_LO, axS, SWT_SZ);
            ntr = 0; ncall = 0; h_sp = 0;
            if (v && dc_sw_key == sw && !M32(in + 0x1C)) kept++;
            rv[v] = (v ? __wrap_func_00611EC0 : func_00611EC0)(sw, in, cols, cst, 0x5555u, 0x6666u, 0x7777u, 0x8888u, 1.5f, 2, 3, 4, 5, 6, 7, -8.5f);
            if (!v) { memcpy(axA, (void *)(uintptr_t)SWT_LO, SWT_SZ); memcpy(trA, tr, ntr * 4); ntrA = ntr; }
        }
        n_++; calls += ncall;
        const int own = M32(in + 0x1C) != 0;
        if (!M32(in + 0x1C)) {   /* the popped block of the object bytes: the native keeps them elsewhere */
            const u32 sz = (A + 0x20) & ~15u, at = g == 0 && sz > 0x20 ? 0x39000u : 0x31000u;
            memset(axA + at, 0, sz); memset((void *)(uintptr_t)(SWT_LO + at), 0, sz);
        }
        if ((rv[0] != rv[1] || memcmp(axA, (void *)(uintptr_t)SWT_LO, SWT_SZ) || ntrA != ntr || memcmp(trA, tr, ntr * 4)) && bad++ < 6) {
            u32 o = 0; while (o < SWT_SZ && axA[o] == ((u8 *)(uintptr_t)SWT_LO)[o]) o++;
            u32 k = 0; while (k < ntr && k < ntrA && trA[k] == tr[k]) k++;
            printf("611EC0 MISMATCH seed %u (N %u rays %u): v0 %08x/%08x trace %u/%u (first diff %u: %08x/%08x), mem diff at %08x\n", seed, N, nr, rv[0], rv[1],
                   ntrA, ntr, k, k < ntrA ? trA[k] : 0, k < ntr ? tr[k] : 0, SWT_LO + o);
        }
        if (!own) bad += wr_cast(seed, sw, N, A);
        }
    }
    printf("func_005F37A0: %ld whole rays (%ld shape and filter calls)\n", wr_n, wr_c);
    printf("func_00611EC0: %ld casts (%ld on kept marks, %ld stub calls), %ld mismatches\n", n_, kept, calls, bad);
    return bad != 0 || kept < 1000;
}

/* ---- func_0039BAD0 NNOptMotionObject pose sample (translated, channel helpers and key decoders included) vs native:
 * random motion objects with 0-12 bones (also 0 / negative counts), constant channels (word -1), key streams of every
 * kind (translation / scale: 0x8000 none, 0 one value, 0x4000 / 0xC000 three; rotation: 0x8000, 0x4000 with sub-kinds
 * 0x1000-0x3000, 0 / 0xC000 full), end flags (0x2000; rotation 0x800), frames before / at / past the next key and
 * several keys ahead, rotation dots on both sides of the arc-correction limit and negative. Mocks: 0x518EE0 (key
 * frame out + v0, 0 for the bind-pose path), 0x51CF00, 0x39AC60 (switches the motion data sometimes). Compared:
 * memory, call trace, v0 ---- */
extern "C" {
u32 func_0039BAD0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 __wrap_func_0039BAD0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
}
#define NN_LO 0x00F80000u
#define NN_SZ 0x00020000u
static u8 nnS[NN_SZ], nnA[NN_SZ];
static f32 nn_frame; static u32 nn_v0, nn_md2;
static void nn_put(u32 a, f32 f) { memcpy((void *)(uintptr_t)a, &f, 4); }
extern "C" u32 func_00518EE0(u32 a0, u32 a1, u32, u32, u32, u32, u32, u32, f32 f12, f32 f13, f32 f14, f32, f32, f32, f32, f32) {
    T(0x518E); T(a1); T(fbits(f12)); T(fbits(f13)); T(fbits(f14));
    nn_put(a0, nn_frame); return nn_v0;
}
extern "C" u32 func_0051CF00(u32 a0, u32 a1, u32 a2, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {
    T(0x51CF); T(a0); T(a1); T(a2); return hsh(++ncall, 0x51CF);
}
extern "C" u32 func_0039AC60(u32 a0, u32 a1, u32 a2, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {
    T(0x39AC); T(a0); T(a1); T(a2);
    const u32 h = hsh(++ncall, 0x39AC);
    if (h & 1) M32(a0 + 4) = nn_md2;
    return h;
}
static u32 nn_rf(u32 seed, u32 k, f32 lo, f32 hi) {   /* random float bits in [lo, hi) */
    const f32 f = lo + (hi - lo) * (f32)(hsh(seed, k) >> 8) / 16777216.0f; return fbits(f);
}
/* key stream at p (up to 0x300 bytes): increasing 11-bit times ending at 2047; returns the number of keys, key i's
 * address in ka[i] */
static u32 nn_stream(u32 seed, u32 salt, u32 p, int rot, u32 *ka) {
    u32 tm = hsh(seed, salt) % 40, n = 0;
    while (n < 60) {
        const u32 h = hsh(seed, salt + 1 + n);
        u32 kind = (h & 3) << 14, hd;
        if (rot && kind == 0x4000u) kind |= (1u + (h >> 2) % 3) << 12;
        hd = kind | (tm > 2047 ? 2047 : tm);
        if (!rot && (h >> 4 & 15) == 0) hd |= 0x2000u;   /* stray end flags in the stream */
        if (rot && (h >> 4 & 15) == 0) hd |= 0x800u;
        ka[n++] = p;
        M16(p) = (uint16_t)hd;
        u32 sz = 2;
        if (rot) sz = (kind & 0xC000u) == 0x8000u ? 2 : (kind & 0xC000u) == 0x4000u ? 6 : 10;
        else sz = kind == 0x8000u ? 2 : kind == 0 ? 4 : 8;
        for (u32 j = 2; j < sz; j += 2) M16(p + j) = (uint16_t)hsh(seed, salt + 100 + 8 * n + j);
        p += sz;
        if (tm >= 2047) break;
        tm += 1 + (h >> 8) % ((h >> 20 & 1) ? 400 : 60);
    }
    return n;
}
static void nn_chan(u32 seed, u32 salt, u32 ch, u32 sp, int rot, f32 t) {
    const u32 h = hsh(seed, salt);
    for (u32 k = 0; k < (rot ? 0x40u : 0x28u); k += 4) M32(ch + k) = nn_rf(seed, salt + 1 + k, -2.0f, 2.0f);
    if ((h & 7) == 0) { M32(ch) = 0xFFFFFFFFu; return; }
    u32 ka[64];
    const u32 n = nn_stream(seed, salt + 0x1000, sp, rot, ka);
    const u32 j = hsh(seed, salt + 2) % n;   /* the next key */
    const u32 hd = M16(ka[j]);
    M16(ch) = (uint16_t)hsh(seed, salt + 3);
    M16(ch + 2) = (uint16_t)(hd | ((h >> 3 & 7) == 0 ? (rot ? 0x800u : 0x2000u) : 0u));
    f32 tn = (f32)(hd & 0x7FF), tp = j ? (f32)(M16(ka[j - 1]) & 0x7FF) : tn - 3.0f;
    if ((h >> 6 & 7) == 0) tp = tn;   /* zero key span */
    nn_put(ch + 4, tp); nn_put(ch + 8, tn);
    const u32 nx = j + 1 < n ? ka[j + 1] : ka[j];
    if (rot) {
        M32(ch + 0x2C) = ka[j]; M32(ch + 0x30) = nx;
        const u32 g = h >> 9 & 7;
        nn_put(ch + 0x38, g == 0 ? 1.0f : g == 1 ? 0.99999f : g == 2 ? 1.2f : g == 3 ? -0.5f : (f32)(hsh(seed, salt + 4) % 2000) / 1000.0f - 1.0f);
        nn_put(ch + 0x34, (h >> 12 & 3) ? 1.0f / (tn - tp + 1.0f) : 0.0f);
    } else {
        M32(ch + 0x14) = ka[j]; M32(ch + 0x18) = nx;
        nn_put(ch + 0x24, (h >> 12 & 3) ? 1.0f / (tn - tp + 1.0f) : 0.0f);
    }
    (void)t;
}
int test_nn(void) {
    long bad = 0, n_ = 0, calls = 0, adv = 0;
    for (u32 seed = 1; seed <= 20000; seed++) {
        seedv = seed * 0x9E3779B97F4A7C15ull;
        memset((void *)(uintptr_t)NN_LO, 0, NN_SZ);
        const u32 mo = NN_LO, md = NN_LO + 0x100, pose = NN_LO + 0x1000, rotc = NN_LO + 0x2000;
        nn_md2 = NN_LO + 0x180;
        const u32 g = hsh(seed, 1);
        int32_t nb = (int32_t)(g % 13);
        if ((g >> 8 & 15) == 0) nb = -(int32_t)(g >> 12 & 3);
        M32(mo + 4) = md;
        M32(md) = hsh(seed, 2); M16(md + 4) = (uint16_t)hsh(seed, 3); M16(md + 6) = (uint16_t)hsh(seed, 4); M32(md + 0xC) = (u32)nb;
        M32(nn_md2) = hsh(seed, 5); M16(nn_md2 + 4) = 7; M16(nn_md2 + 6) = 9;
        M32(nn_md2 + 0xC) = (u32)(nb > 0 ? (int32_t)(hsh(seed, 6) % (u32)(nb + 1)) : nb);
        const f32 t = (g >> 16 & 7) == 0 ? -3.0f : (f32)(hsh(seed, 7) % 2040) + ((g >> 19 & 1) ? 0.5f : 0.0f);
        nn_frame = t;
        nn_v0 = (g >> 20 & 15) == 0 ? 0 : hsh(seed, 8) | 1;
        nn_put(mo + 8, (g >> 24 & 3) == 0 ? t + 1.0f : t - (f32)(hsh(seed, 9) % 50));
        M32(mo + 0xC) = rotc;
        for (u32 k = 0; k < 6; k++) M32(mo + 0x10 + 4 * k) = NN_LO + 0x3000 + 0x400 * k;
        u32 sp = NN_LO + 0x8000;
        const int32_t nc = nb > 0 ? nb : 0;
        for (int32_t b = 0; b < nc; b++) {
            nn_chan(seed, 0x10000 + 0x800 * b, rotc + 0x40 * b, sp, 1, t); sp += 0x300;
            for (u32 k = 0; k < 6; k++) { nn_chan(seed, 0x10000 + 0x800 * b + 0x100 * (k + 1), NN_LO + 0x3000 + 0x400 * k + 0x28 * b, sp, 0, t); sp += 0x300; }
        }
        for (u32 k = 0; k < 0x30 * 12; k += 4) M32(pose + k) = hsh(seed, 0x9000 + k);
        memcpy(nnS, (void *)(uintptr_t)NN_LO, NN_SZ);
        u32 rv[2];
        for (int v = 0; v < 2; v++) {
            memcpy((void *)(uintptr_t)NN_LO, nnS, NN_SZ);
            ntr = 0; ncall = 0; h_sp = 0;
            rv[v] = (v ? __wrap_func_0039BAD0 : func_0039BAD0)(pose, 0x1234u, mo, 0x5555u, 0x6666u, 0x7777u, 0x8888u, 0x9999u, t, 2, 3, 4, 5, 6, 7, -8.5f);
            if (!v) { memcpy(nnA, (void *)(uintptr_t)NN_LO, NN_SZ); memcpy(trA, tr, ntr * 4); ntrA = ntr; }
        }
        n_++; calls += ncall;
        for (int32_t b = 0; b < nc; b++) adv += M32(rotc + 0x40 * b + 0x30) != ((u32 *)(void *)nnS)[(rotc + 0x40 * b + 0x30 - NN_LO) / 4];
        if ((rv[0] != rv[1] || memcmp(nnA, (void *)(uintptr_t)NN_LO, NN_SZ) || ntrA != ntr || memcmp(trA, tr, ntr * 4)) && bad++ < 6) {
            u32 o = 0; while (o < NN_SZ && nnA[o] == ((u8 *)(uintptr_t)NN_LO)[o]) o++;
            u32 k = 0; while (k < ntr && k < ntrA && trA[k] == tr[k]) k++;
            printf("39BAD0 MISMATCH seed %u (bones %d): v0 %08x/%08x trace %u/%u (first diff %u), mem diff at %08x (%08x/%08x)\n", seed, nb, rv[0], rv[1],
                   ntrA, ntr, k, NN_LO + o, o < NN_SZ ? ((u32 *)(void *)nnA)[o / 4] : 0, o < NN_SZ ? M32(NN_LO + (o & ~3u)) : 0);
        }
    }
    printf("func_0039BAD0: %ld samples (%ld mock calls, %ld rotation key advances), %ld mismatches\n", n_, calls, adv, bad);
    return bad != 0;
}

/* ---- func_00630FE0 MOPP AABB query walk (translated, recursion included) vs native: random well-formed MOPP trees
 * (axis / diagonal splits with 8- and 16-bit offsets, double / single / 24-bit cuts, 8-24-bit jumps, chunk jumps,
 * rescales, primitive offsets, properties, 0x0D skips, terminals of every width, returns), random scaled and unscaled
 * query boxes around the tree's planes, a hit array that fills up (0x5484A0 grows it) and the once-flag at 0x8A4D40
 * clear (0x5B6E50). Compared: memory, call trace, v0 ---- */
extern "C" {
u32 func_00630FE0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 __wrap_func_00630FE0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
}
#ifndef M8
#define M8(a) (*(volatile u8 *)(uintptr_t)(a))
#endif
#define MQT_LO 0x00FA0000u
extern "C" u32 func_00554BF0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) { h_trap++; return 0; }   /* error path: never */
extern "C" u32 func_00555C20(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) { h_trap++; return 0; }
extern "C" u32 func_00555B10(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) { h_trap++; return 0; }
#define MQT_SZ 0x00020000u
static u8 mqS[MQT_SZ], mqA[MQT_SZ];
extern "C" u32 func_005484A0(u32 a0, u32 a1, u32 a2, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {
    T(0x5484); T(a0); T(a1); T(a2);
    M32(a0 + 8) = (M32(a0 + 8) & 0xC0000000u) | ((M32(a0 + 8) & 0x3FFFFFFFu) + 1 + (hsh(++ncall, a2) & 7));
    return hsh(ncall, 0x5484);
}
extern "C" u32 func_005B6E50(u32 a0, u32 a1, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {
    T(0x5B6E); T(a0); T(a1);
    const u32 h = hsh(++ncall, 0x5B6E);
    return (h & 3) ? (h | 1) & 0xFF01u : 0x100u;   /* low byte 0 sometimes: the flag stays clear */
}
static u32 mq_seed, mq_n, mq_pool[4];   /* 24-bit cut values shared with the unscaled query (equal-value compares) */
static u32 mq_r(u32 k) { return hsh(mq_seed, 0x40000 + (mq_n++ ^ (k << 20))); }
static u32 mq_gen(u32 p, u32 end, int depth);
static u32 mq_leaf(u32 p) {
    const u32 h = mq_r(1);
    switch (h % 6) {
    case 0: M8(p) = 0x00; return p + 1;
    case 1: case 2: M8(p) = (u8)(0x30 + (h >> 4) % 32); return p + 1;
    default: {
        const u32 w = (h >> 8) % 4;
        M8(p) = (u8)(0x50 + w);
        for (u32 j = 0; j <= w; j++) M8(p + 1 + j) = (u8)mq_r(2 + j);
        return p + 2 + w;
    }
    }
}
static u32 mq_two(u32 p, u32 hdr, u32 end, int depth, u32 offpos, int wide) {   /* left child at p + hdr, right after it */
    const u32 l = mq_gen(p + hdr, end, depth + 1);
    const u32 off = l - (p + hdr);
    if (!wide && off > 255) return 0;
    if (wide) { M8(p + offpos) = (u8)(off >> 8); M8(p + offpos + 1) = (u8)off; }
    else M8(p + offpos) = (u8)off;
    return mq_gen(l, end, depth + 1);
}
static u32 mq_gen(u32 p, u32 end, int depth) {
    if (depth > 7 || p + 64 > end) return mq_leaf(p);
    const u32 h = mq_r(3);
    const u32 kind = h % 20;
    const u32 b1 = mq_r(4) & 0xFF, b2 = mq_r(5) & 0xFF;
    switch (kind) {
    case 0: case 1: return mq_leaf(p);
    case 2: case 3: {   /* axis split */
        M8(p) = (u8)(0x10 + (h >> 8) % 3); M8(p + 1) = (u8)(b1 < b2 ? b1 : b2); M8(p + 2) = (u8)(b1 < b2 ? b2 : b1);
        const u32 r = mq_two(p, 4, end, depth, 3, 0); return r ? r : mq_leaf(p);
    }
    case 4: case 5: {   /* diagonal split */
        M8(p) = (u8)(0x13 + (h >> 8) % 10); M8(p + 1) = (u8)b1; M8(p + 2) = (u8)b2;
        const u32 r = mq_two(p, 4, end, depth, 3, 0); return r ? r : mq_leaf(p);
    }
    case 6: {   /* double cut */
        M8(p) = (u8)(0x20 + (h >> 8) % 3); M8(p + 1) = (u8)b1;
        const u32 r = mq_two(p, 3, end, depth, 2, 0); return r ? r : mq_leaf(p);
    }
    case 7: {   /* 16-bit split: o1 padding before the left child */
        const u32 pad = (h >> 12) % 3;
        M8(p) = (u8)(0x23 + (h >> 8) % 3); M8(p + 1) = (u8)b1; M8(p + 2) = (u8)b2;   /* unordered: every branch pair */
        M8(p + 3) = 0; M8(p + 4) = (u8)pad;
        for (u32 j = 0; j < pad; j++) M8(p + 7 + j) = (u8)mq_r(6);
        const u32 l = mq_gen(p + 7 + pad, end, depth + 1);
        const u32 off = l - (p + 7);
        M8(p + 5) = (u8)(off >> 8); M8(p + 6) = (u8)off;
        return mq_gen(l, end, depth + 1);
    }
    case 8: M8(p) = (u8)(0x26 + (h >> 8) % 3); M8(p + 1) = (u8)b1; M8(p + 2) = (u8)b2; return mq_gen(p + 3, end, depth + 1);
    case 9: {
        M8(p) = (u8)(0x29 + (h >> 8) % 3);
        const u32 a = mq_pool[(h >> 12) & 3], b = mq_pool[(h >> 14) & 3];
        M8(p + 1) = (u8)(a >> 16); M8(p + 2) = (u8)(a >> 8); M8(p + 3) = (u8)a; M8(p + 4) = (u8)(b >> 16); M8(p + 5) = (u8)(b >> 8); M8(p + 6) = (u8)b;
        return mq_gen(p + 7, end, depth + 1);
    }
    case 10: {   /* jumps over padding */
        const u32 w = (h >> 8) % 3, pad = (h >> 12) % 5;
        M8(p) = (u8)(0x05 + w);
        for (u32 j = 0; j <= w; j++) M8(p + 1 + j) = 0;
        M8(p + 1 + w) = (u8)pad;
        for (u32 j = 0; j < pad; j++) M8(p + 2 + w + j) = (u8)mq_r(8);
        return mq_gen(p + 2 + w + pad, end, depth + 1);
    }
    case 11: M8(p) = (u8)(0x01 + (h >> 8) % 4); M8(p + 1) = (u8)b1; M8(p + 2) = (u8)b2; M8(p + 3) = (u8)mq_r(9); return mq_gen(p + 4, end, depth + 1);
    case 12: { const u32 w = (h >> 8) % 3; M8(p) = (u8)(0x09 + w); const u32 n = w == 2 ? 4 : w + 1;
        for (u32 j = 1; j <= n; j++) M8(p + j) = (u8)mq_r(10 + j); return mq_gen(p + 1 + n, end, depth + 1); }
    case 13: { const u32 w = (h >> 8) % 3, op = (h >> 12) % 4; M8(p) = (u8)(0x60 + 4 * w + op); const u32 n = w == 2 ? 4 : w + 1;
        for (u32 j = 1; j <= n; j++) M8(p + j) = (u8)mq_r(20 + j); return mq_gen(p + 1 + n, end, depth + 1); }
    case 14: M8(p) = 0x0D; for (u32 j = 1; j < 5; j++) M8(p + j) = (u8)mq_r(30 + j); return mq_gen(p + 5, end, depth + 1);
    case 15: if (depth < 3) { M8(p) = 0x0C; M8(p + 1) = 0; M8(p + 2) = (u8)((h >> 8) % 4); return p + 3; } return mq_leaf(p);
    default: {   /* more splits */
        M8(p) = (u8)(0x10 + (h >> 8) % 13); M8(p + 1) = (u8)b1; M8(p + 2) = (u8)b2;
        const u32 r = mq_two(p, 4, end, depth, 3, 0); return r ? r : mq_leaf(p);
    }
    }
}
static const u32 mq_jt[0x6C] = {   /* the ELF's table at 0x827770 */
    0x631b78, 0x631590, 0x631590, 0x631590, 0x631590, 0x631508, 0x631518, 0x631538, 0x631b08, 0x6316a0, 0x631758, 0x631820,
    0x631560, 0x631588, 0x631b08, 0x631b08, 0x631340, 0x631340, 0x631340, 0x631078, 0x6310a8, 0x6310e0, 0x631110, 0x631148,
    0x631178, 0x6311b0, 0x6311f8, 0x631248, 0x631298, 0x631b08, 0x631b08, 0x631b08, 0x6313a8, 0x6313a8, 0x6313a8, 0x6313f0,
    0x6313f0, 0x6313f0, 0x631478, 0x631478, 0x631478, 0x6314a8, 0x6314a8, 0x6314a8, 0x631b08, 0x631b08, 0x631b08, 0x631b08,
    0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968,
    0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968,
    0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x631968, 0x6318f8, 0x631900, 0x631918, 0x631938,
    0x631b08, 0x631b08, 0x631b08, 0x631b08, 0x631b08, 0x631b08, 0x631b08, 0x631b08, 0x631b08, 0x631b08, 0x631b08, 0x631b08,
    0x6319d0, 0x6319d0, 0x6319d0, 0x6319d0, 0x631aa0, 0x631aa0, 0x631aa0, 0x631aa0, 0x631ac8, 0x631ac8, 0x631ac8, 0x631ac8 };
int test_mopp(void) {
    long bad = 0, n_ = 0, hits = 0, grows = 0;
    for (u32 k = 0; k < 0x6C; k++) M32(0x00827770u + 4 * k) = mq_jt[k];
    for (u32 seed = 1; seed <= 200000; seed++) {
        seedv = seed * 0xA24BAED4963EE407ull; mq_seed = seed; mq_n = 0;
        memset((void *)(uintptr_t)MQT_LO, 0, MQT_SZ);
        const u32 code = MQT_LO, chunks = MQT_LO + 0x8000, th = MQT_LO + 0x9000, q = MQT_LO + 0x9100, cobj = MQT_LO + 0x9200;
        const u32 arr = MQT_LO + 0x9300, data = MQT_LO + 0xA000;
        for (u32 k = 0; k < 4; k++) mq_pool[k] = hsh(seed, 90 + k) & 0xFFFFFF;
        mq_gen(code, code + 0x7000, 0);
        for (u32 c = 0; c < 4; c++) mq_gen(chunks + 512 * c, chunks + 512 * c + 400, 5);
        const u32 g = hsh(seed, 1);
        const int sc = (g % 4) ? 0 : (int)(g >> 2 & 1) + 1;   /* query scale: mostly the byte range (plane-boundary hits), else 2-3 times */
        for (u32 a = 0; a < 3; a++) {
            int32_t lo = (int32_t)(hsh(seed, 10 + a) % (280u * (u32)(sc + 1))) - 20, w = (int32_t)(hsh(seed, 20 + a) % (sc ? 200u : 90u));
            if ((hsh(seed, 30 + a) & 7) == 0) w = -(w % 5);
            M32(q + 4 * a) = (u32)lo; M32(q + 0x10 + 4 * a) = (u32)(lo + w);
            M32(q + 0x20 + 4 * a) = hsh(seed, 40 + a) % 64;
            int32_t ulo = (int32_t)(hsh(seed, 50 + a) & 0xFFFFFF) - 0x100000, uw = (int32_t)(hsh(seed, 60 + a) % 0x400000);
            M32(th + 0x10 + 4 * a) = (u32)ulo; M32(th + 0x20 + 4 * a) = (u32)(ulo + uw);
            const u32 e = hsh(seed, 100 + a);   /* unscaled box ends on the tree's 24-bit cut values (+-1) */
            if (e & 1) M32(th + 0x10 + 4 * a) = mq_pool[e >> 1 & 3] + (e >> 3) % 3 - 1;
            if (e & 0x100) M32(th + 0x20 + 4 * a) = mq_pool[e >> 9 & 3] + (e >> 11) % 3 - 1;
        }
        M32(q + 0xC) = hsh(seed, 70); M32(q + 0x1C) = hsh(seed, 71);
        M32(q + 0x2C) = hsh(seed, 72) % 5000; M32(q + 0x30) = hsh(seed, 73) % 12; M32(q + 0x34) = hsh(seed, 74);
        M32(th) = arr; M32(th + 0x30) = cobj; M32(th + 0x34) = (hsh(seed, 75) & 1) ? 0xFFFFFF00u : hsh(seed, 76);
        M32(cobj + 0x20) = chunks;
        M32(arr) = data; M32(arr + 4) = hsh(seed, 77) % 8; M32(arr + 8) = (M32(arr + 4) + hsh(seed, 78) % 4) | ((hsh(seed, 79) & 3) << 30);   /* hkArray flag bits */
        M8(0x008A4D40u) = (hsh(seed, 80) % 50) ? 1 : 0;
        const u32 s1 = hsh(seed, 81) & 0xFFFF;
        memcpy(mqS, (void *)(uintptr_t)MQT_LO, MQT_SZ);
        const u8 flag0 = M8(0x008A4D40u);
        u32 rv[2]; u8 fl[2];
        for (int v = 0; v < 2; v++) {
            memcpy((void *)(uintptr_t)MQT_LO, mqS, MQT_SZ);
            M8(0x008A4D40u) = flag0;
            ntr = 0; ncall = 0; h_sp = 0;
            rv[v] = (v ? __wrap_func_00630FE0 : func_00630FE0)(th, q, code, s1, 0x5555u, 0x6666u, 0x7777u, 0x8888u, 1.5f, 2, 3, 4, 5, 6, 7, -8.5f);
            fl[v] = M8(0x008A4D40u);
            if (!v) { memcpy(mqA, (void *)(uintptr_t)MQT_LO, MQT_SZ); memcpy(trA, tr, ntr * 4); ntrA = ntr; }
        }
        n_++; hits += M32(arr + 4); grows += ncall;
        if ((rv[0] != rv[1] || fl[0] != fl[1] || memcmp(mqA, (void *)(uintptr_t)MQT_LO, MQT_SZ) || ntrA != ntr || memcmp(trA, tr, ntr * 4)) && bad++ < 6) {
            u32 o = 0; while (o < MQT_SZ && mqA[o] == ((u8 *)(uintptr_t)MQT_LO)[o]) o++;
            u32 k = 0; while (k < ntr && k < ntrA && trA[k] == tr[k]) k++;
            printf("630FE0 MISMATCH seed %u: v0 %08x/%08x flag %u/%u trace %u/%u (first diff %u), mem diff at %08x, hits %u/%u\n", seed, rv[0], rv[1],
                   fl[0], fl[1], ntrA, ntr, k, MQT_LO + o, ((u32 *)(void *)mqA)[(arr + 4 - MQT_LO) / 4], M32(arr + 4));
        }
    }
    printf("func_00630FE0: %ld queries (%ld hits, %ld stub calls), %ld mismatches\n", n_, hits, grows, bad);
    return bad != 0;
}

/* ---- func_0062F5E0 MOPP long-ray walk (translated, recursion included) vs native: the MOPP trees of test_mopp, rays
 * crossing / along / outside the planes in both directions (axis-parallel and degenerate ones too), rescales, slab cuts
 * (8- and 24-bit), chunk jumps; leaves through a container (child shape into the frame buffer), an optional filter
 * (hkBool), then the shape's cast with the hit output (key stack, early-out fraction that shortens the ray) or the
 * collector call. Compared: memory, call trace, v0 ---- */
extern "C" {
u32 func_0062F5E0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 __wrap_func_0062F5E0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
}
#define RT_LO 0x00FC0000u
#define RT_SZ 0x00020000u
static u8 rtS[RT_SZ], rtA[RT_SZ];
static void rt_put(u32 a, f32 f) { memcpy((void *)(uintptr_t)a, &f, 4); }
static f32 rt_get(u32 a) { f32 f; memcpy(&f, (void *)(uintptr_t)a, 4); return f; }
static u32 s_gcs(u32 a0, u32 a1, u32 a2, u32 a3, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {   /* container +0x1C */
    T(0x6C5); T(a0); T(a1); T(a3);
    M32(a2) = a1;   /* the frame buffer (not compared) */
    return RT_LO + 0x9600 + 0x40 * (hsh(++ncall, a1) & 1);
}
static u32 s_flt(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {   /* filter +0x8 */
    T(0xF17); T(a1); T(a2); T(a3); T(t0); T(t1);
    const u32 h = hsh(++ncall, t1);
    M8(a0) = (u8)((h & 7) ? 1 : 0);
    return h;
}
static u32 s_sray(u32 a0, u32 a1, u32 a2, u32 a3, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {   /* shape +0x28 */
    T(0x5A1); T(a1); T(a2); T(a3); T(M32(a3 + 0x40));
    const u32 h = hsh(++ncall, a1 ^ M32(a3 + 0x40));
    const int hit = (h & 3) != 0;
    M8(a0) = (u8)hit;
    if (hit) rt_put(a3 + 0x10, rt_get(a3 + 0x10) * (f32)(h >> 8 & 0xFF) / 256.0f);
    return h;
}
static u32 s_scol(u32 a0, u32 a1, u32 a2, u32 a3, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {   /* shape +0x18 */
    T(0x5C0); T(a0); T(a1); T(M32(a2)); T(M32(a2 + 4)); T(M32(a2 + 8)); T(M32(a2 + 12)); T(a3);
    const u32 h = hsh(++ncall, M32(a2 + 4));
    if (h & 1) rt_put(a3 + 4, rt_get(a3 + 4) * (f32)(h >> 8 & 0xFF) / 256.0f);
    return h;
}
int test_ray(void) {
    long bad = 0, n_ = 0, calls = 0;
    for (u32 k = 0; k < 0x6C; k++) M32(0x008275C0u + 4 * k) = 0;
    {   /* the ELF's table at 0x8275C0 */
        static const u32 jt[0x6C] = {
            0x630b20, 0x630440, 0x630440, 0x630440, 0x630440, 0x6303b0, 0x6303c0, 0x6303e0, 0x630ab0, 0x630800, 0x630880, 0x630910,
            0x630408, 0x630438, 0x630ab0, 0x630ab0, 0x62fab0, 0x62fab0, 0x62fab0, 0x62f6a0, 0x62f6e0, 0x62f728, 0x62f768, 0x62f7b0,
            0x62f7f0, 0x62f838, 0x62f890, 0x62f8f0, 0x62f950, 0x630ab0, 0x630ab0, 0x630ab0, 0x62f9b0, 0x62f9b0, 0x62f9b0, 0x62fa10,
            0x62fa10, 0x62fa10, 0x630188, 0x630188, 0x630188, 0x630100, 0x630100, 0x630100, 0x630ab0, 0x630ab0, 0x630ab0, 0x630ab0 };
        for (u32 k = 0; k < 48; k++) M32(0x008275C0u + 4 * k) = jt[k];
        for (u32 k = 0x30; k < 0x50; k++) M32(0x008275C0u + 4 * k) = 0x6306c8;
        M32(0x008275C0u + 4 * 0x50) = 0x630658; M32(0x008275C0u + 4 * 0x51) = 0x630660;
        M32(0x008275C0u + 4 * 0x52) = 0x630678; M32(0x008275C0u + 4 * 0x53) = 0x630698;
        for (u32 k = 0x54; k < 0x60; k++) M32(0x008275C0u + 4 * k) = 0x630ab0;
        for (u32 k = 0x60; k < 0x64; k++) M32(0x008275C0u + 4 * k) = 0x6309b0;
        for (u32 k = 0x64; k < 0x68; k++) M32(0x008275C0u + 4 * k) = 0x630a48;
        for (u32 k = 0x68; k < 0x6C; k++) M32(0x008275C0u + 4 * k) = 0x630a70;
    }
    for (u32 seed = 1; seed <= 60000; seed++) {
        seedv = seed * 0x9FB21C651E98DF25ull; mq_seed = seed ^ 0x5A5A5A; mq_n = 0;
        memset((void *)(uintptr_t)RT_LO, 0, RT_SZ);
        const u32 code = RT_LO, chunks = RT_LO + 0x8000, th = RT_LO + 0x9000, ci = RT_LO + 0x9100, q = RT_LO + 0x9200, ray = RT_LO + 0x9300;
        const u32 ctr = RT_LO + 0x9400, flt = RT_LO + 0x9420, out = RT_LO + 0x9700, col = RT_LO + 0x9800, col2 = RT_LO + 0x9880;
        for (u32 k = 0; k < 4; k++) mq_pool[k] = hsh(seed, 90 + k) % 300;
        mq_gen(code, code + 0x7000, 0);
        for (u32 c = 0; c < 4; c++) mq_gen(chunks + 512 * c, chunks + 512 * c + 400, 5);
        const u32 g = hsh(seed, 1);
        /* the ray: from / to in the byte range, sometimes axis-parallel, reversed or degenerate */
        for (u32 a = 0; a < 4; a++) {
            const f32 fr = (g >> 14 & 1) ? (f32)(hsh(seed, 120 + a) & 0xFFFFF) / 1048576.0f : 0.0f;   /* rounded sums too */
            const f32 f = (f32)(int32_t)(hsh(seed, 10 + a) % 300) - 20.0f + (f32)(hsh(seed, 20 + a) & 3) * 0.25f + fr;
            f32 t = (f32)(int32_t)(hsh(seed, 30 + a) % 300) - 20.0f + (f32)(hsh(seed, 40 + a) & 3) * 0.25f - fr * 0.375f;
            if ((hsh(seed, 50 + a) & 7) == 0) t = f;
            rt_put(ray + 4 * a, f); rt_put(ray + 16 + 4 * a, t);
        }
        if ((g & 31) == 0) for (u32 a = 0; a < 4; a++) rt_put(ray + 16 + 4 * a, rt_get(ray + 4 * a));
        for (u32 a = 0; a < 4; a++) {
            rt_put(q + 4 * a, (f32)(int32_t)(hsh(seed, 60 + a) % 9) - 4.0f);
            const f32 fw = (g >> 15 & 1) ? (f32)(hsh(seed, 130 + a) & 0xFFFFF) / 1048576.0f : 0.0f;
            rt_put(th + 0x20 + 4 * a, (f32)(int32_t)(hsh(seed, 70 + a) % 400) - 50.0f + fw);
            rt_put(th + 0x30 + 4 * a, (f32)(int32_t)(hsh(seed, 80 + a) % 400) - 50.0f - fw * 0.625f);
            rt_put(ci + 0x10 + 4 * a, (f32)(int32_t)(hsh(seed, 100 + a) % 7) - 3.0f);
        }
        M32(q + 0x10) = hsh(seed, 110) % 4; rt_put(q + 0x14, (g >> 5 & 1) ? 1.0f : 0.5f); M32(q + 0x18) = hsh(seed, 111) % 3000; M32(q + 0x1C) = hsh(seed, 112);
        M32(th + 0x10) = ci; M32(ci + 0x20) = chunks; rt_put(th + 0x14, (g >> 6 & 1) ? 1.0f : 0.75f);
        M32(th + 0x44) = (g >> 7 & 3) == 0 ? 0 : flt;
        rt_put(th + 0x54, (g >> 9 & 3) == 0 ? 0.5f : 1.0f);
        M32(th + 0x58) = (g >> 11 & 1) ? out : 0;
        M32(th + 0x5C) = col2; M32(th + 0x60) = col; M32(th + 0x64) = ctr; M32(th + 0x68) = (g >> 12 & 1) ? 0xFFFFFF00u : hsh(seed, 113);
        rt_put(out + 0x10, 1.0f); M32(out + 0x40) = hsh(seed, 114) % 3;
        M32(col + 8) = hsh(seed, 115); rt_put(col2 + 4, 1.0f);
        M32(ctr) = RT_LO + 0x9500; M32(RT_LO + 0x9500 + 0x1C) = 0x00100090u;
        M32(flt) = RT_LO + 0x9540; M32(RT_LO + 0x9540 + 0x08) = 0x00100094u;
        for (u32 s = 0; s < 2; s++) { M32(RT_LO + 0x9600 + 0x40 * s) = RT_LO + 0x9580; }
        M32(RT_LO + 0x9580 + 0x28) = 0x00100098u; M32(RT_LO + 0x9580 + 0x18) = 0x0010009Cu;
        M8(0x008A4D38u) = (hsh(seed, 116) % 50) ? 1 : 0;
        const u32 chunk = hsh(seed, 117) & 0xFFFF;
        const u32 rp = (g >> 13 & 15) == 0 ? ray + 8 : ray;   /* a ray not 16-byte aligned now and then */
        if (rp != ray) memmove((void *)(uintptr_t)(ray + 8), (void *)(uintptr_t)ray, 32);
        memcpy(rtS, (void *)(uintptr_t)RT_LO, RT_SZ);
        const u8 flag0 = M8(0x008A4D38u);
        u32 rv[2]; u8 fl[2];
        for (int v = 0; v < 2; v++) {
            memcpy((void *)(uintptr_t)RT_LO, rtS, RT_SZ);
            M8(0x008A4D38u) = flag0;
            ntr = 0; ncall = 0; h_sp = 0;
            rv[v] = (v ? __wrap_func_0062F5E0 : func_0062F5E0)(th, q, code, rp, chunk, 0x6666u, 0x7777u, 0x8888u, 1.5f, 2, 3, 4, 5, 6, 7, -8.5f);
            fl[v] = M8(0x008A4D38u);
            if (!v) { memcpy(rtA, (void *)(uintptr_t)RT_LO, RT_SZ); memcpy(trA, tr, ntr * 4); ntrA = ntr; }
        }
        n_++; calls += ncall;
        if ((rv[0] != rv[1] || fl[0] != fl[1] || memcmp(rtA, (void *)(uintptr_t)RT_LO, RT_SZ) || ntrA != ntr || memcmp(trA, tr, ntr * 4)) && bad++ < 6) {
            u32 o = 0; while (o < RT_SZ && rtA[o] == ((u8 *)(uintptr_t)RT_LO)[o]) o++;
            u32 k = 0; while (k < ntr && k < ntrA && trA[k] == tr[k]) k++;
            printf("62F5E0 MISMATCH seed %u: v0 %08x/%08x flag %u/%u trace %u/%u (first diff %u: %08x/%08x), mem diff at %08x (%08x/%08x)\n", seed, rv[0], rv[1],
                   fl[0], fl[1], ntrA, ntr, k, k < ntrA ? trA[k] : 0, k < ntr ? tr[k] : 0, RT_LO + o,
                   o < RT_SZ ? ((u32 *)(void *)rtA)[o / 4] : 0, o < RT_SZ ? M32(RT_LO + (o & ~3u)) : 0);
        }
    }
    printf("func_0062F5E0: %ld rays (%ld stub calls), %ld mismatches\n", n_, calls, bad);
    return bad != 0;
}

/* ---- func_005F3840 (translated) vs native: element lists of 0-40 (and negative counts), field values small, huge
 * and negative (wrapping sums, sign flips, equal maxima) ---- */
extern "C" {
u32 func_005F3840(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 __wrap_func_005F3840(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
}
int test_tsm(void) {
    long bad = 0, n_ = 0;
    const u32 B = 0x00F60000u;
    for (u32 seed = 1; seed <= 200000; seed++) {
        seedv = seed * 0xD1B54A32D192ED03ull;
        memset((void *)(uintptr_t)B, 0, 0x2000);
        const u32 g = hsh(seed, 0);
        const int32_t n = (g & 31) == 0 ? -(int32_t)(g >> 5 & 3) : (int32_t)(g >> 5) % 41;
        const u32 th = B, arr = B + 0x100, el = B + 0x400;
        M32(th + 0x2C) = (u32)n; M32(th + 0x28) = arr;
        for (int32_t k = 0; k < 40; k++) {
            const u32 e = el + 0x60 * (hsh(seed, 1000 + k) % 48);   /* shared elements now and then */
            M32(arr + 4 * k) = e;
            const u32 h = hsh(seed, 2000 + k), w = h & 7;
            M32(e + 0x0C) = w == 0 ? hsh(seed, 3000 + k) : w == 1 ? 0x7FFFFF00u + (h >> 24) : (h >> 8) & 0xFFFF;
            M32(e + 0x14) = w == 2 ? hsh(seed, 4000 + k) : (h >> 3) & 0xFF;
            M32(e + 0x50) = w == 3 ? hsh(seed, 5000 + k) : w == 4 ? 0x01000000u : (h >> 12) & 0x3F;
        }
        h_sp = 0;
        const u32 r0 = func_005F3840(th, 0x11, 0x22, 0x33, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        const u32 r1 = __wrap_func_005F3840(th, 0x11, 0x22, 0x33, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        n_++;
        if (r0 != r1 && bad++ < 6) printf("5F3840 MISMATCH seed %u n %d: %08x / %08x\n", seed, n, r0, r1);
    }
    printf("func_005F3840: %ld lists, %ld mismatches\n", n_, bad);
    return bad != 0;
}

/* ---- func_005CABB0 (translated) vs native: batches of 0-4 entities (negative counts too), each either a single shape
 * (getAabb) or 1-20 / 256-300 child AABBs through a container (first / next / enabled / child shape keys, fewer keys
 * than entries now and then); 0x5A9530 mock fills the whole frame block (transforms, 0-4 sub-step records, a negative
 * count now and then); AABBs with fractions, inverted ones, a NaN component now and then; clamp limits that bite; the
 * stack allocator fast / slow path and the free when the buffer is the block start; 0x5CD2A0 a stable signed sort of
 * the (min.x, index) pairs. Compared: memory, call trace (frame addresses excluded), v0 ---- */
extern "C" {
u32 func_005CABB0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 __wrap_func_005CABB0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
}
#define CBT_LO 0x01000000u
#define CBT_SZ 0x00020000u
static u8 cbS[CBT_SZ], cbA[CBT_SZ];
static f32 cb_rf(u32 h, f32 span) { return (f32)(int32_t)(h % 2001 - 1000) * span / 1000.0f + (f32)(h >> 20 & 7) * 0.125f; }
static u32 cb_fbits(f32 f) { u32 u; memcpy(&u, &f, 4); return u; }
extern "C" u32 func_005A9530(u32 a0, u32 a1, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {
    T(0x5A95); T(a0);
    const u32 h0 = hsh(++ncall, a0);
    for (u32 k = 0; k < 0x1A0; k += 4) {
        const u32 h = hsh(h0, k);
        *(volatile f32 *)(uintptr_t)(a1 + k) = (k >= 0x120 && (k & 0xF) == 0xC && k < 0x1A0 && ((k >> 4) & 3) == 3) ? 1.0f
            : (f32)(int32_t)(h % 401 - 200) / 100.0f + (f32)(h >> 24 & 3) * 0.03125f;
    }
    M32(a1) = a0;
    M32(a1 + 0x110) = (u32)((int32_t)(h0 % 6) - 1);
    return h0;
}
extern "C" u32 func_005CD2A0(u32 a0, u32 a1, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {
    T(0x5CD2); T(a1);
    for (u32 i = 1; i < a1; i++) {   /* stable insertion sort of (int key, u32 value) pairs */
        const u32 k = M32(a0 + 8 * i), v = M32(a0 + 8 * i + 4);
        u32 j = i;
        while (j > 0 && (int32_t)M32(a0 + 8 * (j - 1)) > (int32_t)k) { M32(a0 + 8 * j) = M32(a0 + 8 * (j - 1)); M32(a0 + 8 * j + 4) = M32(a0 + 8 * (j - 1) + 4); j--; }
        M32(a0 + 8 * j) = k; M32(a0 + 8 * j + 4) = v;
    }
    return hsh(++ncall, a1);
}
static u32 s_cba(u32 a0, u32 a1, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {   /* allocator +0x1C */
    T(0xA110); T(a0); T(a1); ++ncall;
    return CBT_LO + 0x18000;
}
static u32 s_cbf(u32 a0, u32 a1, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {   /* allocator +0x20 */
    T(0xF4EE); T(a0); T(a1);
    return hsh(++ncall, a1);
}
static u32 cb_regs;   /* test_bpu: also a3 / t0 (what 0x636AB0 left for its 0x5CABB0 call; the 0x5CABB0 native passes its
                       * entry a3 / t0 here, the translation the previous entity's quantisation leftovers: not getAabb arguments) */
static u32 s_cbaabb(u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32, u32, u32, f32 f12, f32, f32, f32, f32, f32, f32, f32) {   /* shape getAabb */
    T(0xAABB); T(a0); T(a1); T(cb_fbits(f12));
    if (cb_regs) { T(a3); T(t0); }
    const u32 h0 = hsh(++ncall, a0 ^ a1);
    for (u32 k = 0; k < 4; k++) {
        const u32 h = hsh(h0, k);
        const f32 c = cb_rf(h, 60.0f), e = (f32)(h >> 8 & 0xFF) / 16.0f;
        f32 lo = c - e, hi = c + e;
        if ((h & 0x3F) == 1) { const f32 t = lo; lo = hi; hi = t; }
        if ((h & 0x1FF) == 2) lo = __builtin_nanf("");
        *(volatile f32 *)(uintptr_t)(a2 + 4 * k) = lo;
        *(volatile f32 *)(uintptr_t)(a2 + 0x10 + 4 * k) = hi;
    }
    return h0;
}
static u32 s_cbcont(u32 a0, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {   /* getContainer */
    T(0xC047); T(a0); ++ncall;
    return M32(a0 + 4);
}
static u32 s_cbfirst(u32 a0, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {
    T(0xF125); T(a0); ++ncall;
    return M32(a0 + 4) ? 0u : 0xFFFFFFFFu;
}
static u32 s_cbnext(u32 a0, u32 a1, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {
    T(0x7E87); T(a0); T(a1); ++ncall;
    return a1 + 1 < M32(a0 + 4) ? a1 + 1 : 0xFFFFFFFFu;
}
static u32 s_cbchild(u32 a0, u32 a1, u32 a2, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {
    T(0xC41D); T(a0); T(a1);
    M32(a2) = a1;   /* the frame buffer (not compared) */
    return M32(a0 + 8) + 0x20 * (hsh(++ncall, a1) & 3);
}
static u32 s_cbvalid(u32 a0, u32 a1, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32) {
    T(0x7A11); T(a0); T(a1);
    const u32 h = hsh(++ncall, a1);
    return (h & 7) ? (h | 1) : 0;
}
int test_cab(void) {
    long bad = 0, n_ = 0, calls = 0;
    for (u32 seed = 1; seed <= 30000; seed++) {
        seedv = seed * 0xA24BAED4963EE407ull;
        memset((void *)(uintptr_t)CBT_LO, 0, CBT_SZ);
        const u32 g = hsh(seed, 0);
        const u32 in = CBT_LO, arr = CBT_LO + 0x100, A = CBT_LO + 0x200, vtA = CBT_LO + 0x280;
        const u32 vtS = CBT_LO + 0x300, vtC = CBT_LO + 0x340, vtK = CBT_LO + 0x380, kids = CBT_LO + 0x3C0;
        for (u32 k = 0; k < 4; k++) {   /* the quantisation limits (constant data of the game) */
            *(volatile f32 *)(uintptr_t)(0x0076D750u + 4 * k) = (g >> 3 & 1) ? 1e30f : (f32)(int32_t)(200 + hsh(seed, 10 + k) % 800);
            *(volatile f32 *)(uintptr_t)(0x008198A0u + 4 * k) = (g >> 4 & 1) ? -1e30f : -(f32)(int32_t)(hsh(seed, 20 + k) % 40);
        }
        rt_put(in + 4, (f32)(int32_t)(hsh(seed, 1) % 9) * 0.25f);
        for (u32 k = 0; k < 4; k++) {
            rt_put(in + 0x20 + 4 * k, cb_rf(hsh(seed, 30 + k), 50.0f));
            rt_put(in + 0x30 + 4 * k, cb_rf(hsh(seed, 40 + k), 50.0f));
            rt_put(in + 0x40 + 4 * k, (f32)(int32_t)(1 + hsh(seed, 50 + k) % 16) * ((g >> 9 & 3) ? 0.5f : 64.0f));   /* wide offsets: shifts by 4 */
        }
        M32(0x00872F58u) = A; M32(A) = vtA;
        M32(vtA + 0x1C) = 0x001000A0u; M32(vtA + 0x20) = 0x001000A4u;
        const u32 cur = CBT_LO + 0x10000;
        M32(A + 0xC) = cur; M32(A + 0x14) = (g >> 5 & 3) ? cur : cur - 0x40; M32(A + 0x18) = cur + ((g >> 7 & 7) ? 0x4000 : 0x40);
        M32(vtS + 0x1C) = 0x001000A8u; M32(vtS + 0x24) = 0x001000ACu;
        M32(vtC + 0x10) = 0x001000B0u; M32(vtC + 0x14) = 0x001000B4u; M32(vtC + 0x1C) = 0x001000B8u; M32(vtC + 0x20) = 0x001000BCu;
        M32(vtK + 0x24) = 0x001000ACu;
        for (u32 k = 0; k < 4; k++) M32(kids + 0x20 * k) = vtK;
        const int32_t cnt = (g & 15) == 0 ? -(int32_t)(g >> 8 & 1) : (int32_t)(g >> 8 & 3) + 1;
        for (int32_t e = 0; e < 4; e++) {
            const u32 E = CBT_LO + 0x1000 + 0x400 * (u32)e, sh = CBT_LO + 0x600 + 0x40 * (u32)e, ct = CBT_LO + 0x800 + 0x40 * (u32)e;
            const u32 ch = CBT_LO + 0x3000 + 0x2600 * (u32)e;
            M32(arr + 4 * (u32)e) = E;
            const u32 h = hsh(seed, 100 + (u32)e);
            M32(E + 0x10) = sh; M32(sh) = vtS; M32(sh + 4) = ct; M32(ct) = vtC; M32(ct + 8) = kids;
            const u32 w = h & 7;
            const u32 n = w < 3 ? 0 : w == 7 ? ((h >> 3 & 1) ? 256 : 256 + (h >> 4) % 45) : 1 + (h >> 4) % 20;
            *(volatile uint16_t *)(uintptr_t)(E + 0x50) = (uint16_t)n;
            M32(E + 0x54) = ch;
            M32(ct + 4) = (h >> 12 & 7) == 0 && n ? n - 1 - (h >> 16) % (n < 4 ? n : 4) : n;   /* keys */
            for (u32 k = 0; k < 4; k++) rt_put(E + 0x130 + 4 * k, cb_rf(hsh(seed, 200 + 4 * (u32)e + k), 60.0f));
            for (u32 k = 0; k < 4; k++) rt_put(E + 0x120 + 4 * k, cb_rf(hsh(seed, 300 + 4 * (u32)e + k), 60.0f));
            rt_put(E + 0x17C, (f32)(int32_t)(hsh(seed, 400 + (u32)e) % 5) * 0.25f);
            rt_put(E + 0x180, (f32)(int32_t)(hsh(seed, 500 + (u32)e) % 9) * 0.5f);
            for (u32 k = 0; k < 4; k++) rt_put(E + 0x160 + 4 * k, cb_rf(hsh(seed, 600 + 4 * (u32)e + k), 5.0f));
            for (u32 k = 0; k < 0x20 * n; k += 4) M32(ch + k) = hsh(seed, 0x10000 + 0x1000 * (u32)e + k);   /* stale entries */
        }
        memcpy(cbS, (void *)(uintptr_t)CBT_LO, CBT_SZ);
        u32 rv[2];
        for (int v = 0; v < 2; v++) {
            memcpy((void *)(uintptr_t)CBT_LO, cbS, CBT_SZ);
            M32(0x00872F58u) = A;
            ntr = 0; ncall = 0; h_sp = 0;
            rv[v] = (v ? __wrap_func_005CABB0 : func_005CABB0)(in, arr, (u32)cnt, 0x3333u, 0x4444u, 0x5555u, 0x6666u, 0x7777u, 1.5f, 2, 3, 4, 5, 6, 7, -8.5f);
            if (!v) { memcpy(cbA, (void *)(uintptr_t)CBT_LO, CBT_SZ); memcpy(trA, tr, ntr * 4); ntrA = ntr; }
        }
        n_++; calls += ncall;
        if ((rv[0] != rv[1] || memcmp(cbA, (void *)(uintptr_t)CBT_LO, CBT_SZ) || ntrA != ntr || memcmp(trA, tr, ntr * 4)) && bad++ < 6) {
            u32 o = 0; while (o < CBT_SZ && cbA[o] == ((u8 *)(uintptr_t)CBT_LO)[o]) o++;
            u32 k = 0; while (k < ntr && k < ntrA && trA[k] == tr[k]) k++;
            printf("5CABB0 MISMATCH seed %u: v0 %08x/%08x trace %u/%u (first diff %u: %08x/%08x), mem diff at %08x (%08x/%08x)\n", seed, rv[0], rv[1],
                   ntrA, ntr, k, k < ntrA ? trA[k] : 0, k < ntr ? tr[k] : 0, CBT_LO + o,
                   o < CBT_SZ ? ((u32 *)(void *)cbA)[o / 4] : 0, o < CBT_SZ ? M32(CBT_LO + (o & ~3u)) : 0);
        }
    }
    printf("func_005CABB0: %ld batches (%ld stub calls), %ld mismatches\n", n_, calls, bad);
    return bad != 0;
}

/* ---- func_005D46C0 (translated, leaves 0x54CCD0 / 0x54F7E0 / 0x54F760 / 0x54F8E0 too) vs native: batches of 0-6
 * motions (negative counts too, a motion twice now and then, member offsets 0 / 0x10 / 0x40 / 4, motions off 16-byte
 * alignment now and then), every type byte (6 7 8 9 and others), the game's limit / reset / max-velocity / packing
 * tables or variants (tiny, huge, NaN), velocities small / clamped / beyond the limits / NaN, damping that floors, zero
 * and denormal inverse inertia, zero and underflowing quaternions, step counters around the 4 / 16 / 256 boundaries,
 * slot thresholds that keep or restart, packed rotations near the current one. Compared: memory, v0 ---- */
extern "C" {
u32 func_005D46C0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 __wrap_func_005D46C0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
}
#define RMI_LO 0x01040000u
#define RMI_SZ 0x00008000u
static u8 rmS[RMI_SZ], rmA[RMI_SZ];
static f32 rm_f(u32 h, f32 span) { return (f32)(int32_t)(h % 20001 - 10000) * span / 10000.0f; }
static f32 rm_get(u32 a) { return *(volatile f32 *)(uintptr_t)a; }
static u32 rm_pk(f32 q, f32 s, f32 b) { const f32 t = q * s + b; u32 u; memcpy(&u, &t, 4); return u >> 6 & 0xFF; }
int test_rmi(void) {
    long bad = 0, n_ = 0;
    const u32 info = RMI_LO, step = RMI_LO + 0x2000, grav = RMI_LO + 0x2010, arr = RMI_LO + 0x2100;
    for (u32 seed = 1; seed <= 120000; seed++) {
        seedv = seed * 0x9E3779B97F4A7C15ull;
        memset((void *)(uintptr_t)RMI_LO, 0, RMI_SZ);
        const u32 g = hsh(seed, 0);
        const f32 NaN = __builtin_nanf("");
        for (u32 k = 0; k < 4; k++) {   /* game constant tables (or variants) */
            rt_put(0x00776C60u + 4 * k, (g & 7) == 0 ? 30.0f : (g & 7) == 1 && k == 1 ? NaN : 1000000.0f);
            rt_put(0x0076D680u + 4 * k, (g >> 3 & 3) == 0 ? rm_f(hsh(seed, 1 + k), 5.0f) : k == 0 ? 1.0f : 0.0f);
            rt_put(0x00819880u + 4 * k, (g >> 5 & 7) == 0 ? rm_f(hsh(seed, 5 + k), 1e6f) : 196736.5f);
            rt_put(0x00819890u + 4 * k, (g >> 5 & 7) == 1 ? rm_f(hsh(seed, 9 + k), 300.0f) : 116.36363220214844f);
        }
        for (u32 i = 0; i < 256; i++) {
            const u32 h = hsh(seed ^ 0x5A5A, i);
            rt_put(0x0081B710u + 4 * i, (h & 63) == 0 ? NaN : (h & 63) == 1 ? 1e30f : (g >> 8 & 3) == 0 ? rm_f(h >> 6, 60.0f) + 60.0f
                   : (f32)(int32_t)i * 0.01f * (f32)(int32_t)(1 + (i >> 3) * (i >> 3)));
        }
        rt_put(step, (f32)(int32_t)(hsh(seed, 20) % 1000) * 0.25f);
        rt_put(step + 8, (g >> 10 & 7) == 0 ? rm_f(hsh(seed, 21), 2.0f) : (g >> 10 & 7) == 1 ? 0.5f : 1.0f / 60.0f);
        rt_put(step + 12, (f32)(int32_t)(hsh(seed, 22) % 100) * 0.125f);
        for (u32 k = 0; k < 4; k++) rt_put(grav + 4 * k, (g >> 13 & 3) ? (k == 1 ? -9.8f / 60.0f : 0.0f) : rm_f(hsh(seed, 23 + k), 3.0f));
        for (u32 r = 0; r < 10; r++) {   /* info rows: thresholds (+0x10 / +0x14), packed thresholds (s16 +0x18 / +0x1A) */
            const u32 P = info + 100 + 28 * (r == 9 ? 255 : r), h = hsh(seed, 30 + r);
            static const uint16_t th[8] = { 0x3C00, 0x3F80, 0x4180, 0x4200, 0x3A00, 0x4000, 0x0000, 0xBF80 };
            rt_put(P + 0x10, (h & 3) == 0 ? 0.001f : (f32)(int32_t)(h >> 2 & 63) * 0.5f);
            rt_put(P + 0x14, (h >> 8 & 3) == 0 ? 0.001f : (f32)(int32_t)(h >> 10 & 63) * 0.5f);
            *(volatile uint16_t *)(uintptr_t)(P + 0x18) = th[h >> 16 & 7];
            *(volatile uint16_t *)(uintptr_t)(P + 0x1A) = th[h >> 19 & 7];
        }
        *(volatile u8 *)(uintptr_t)(info + 293) = (u8)hsh(seed, 40); *(volatile u8 *)(uintptr_t)(info + 294) = (u8)hsh(seed, 41);
        const int32_t n = (g >> 15 & 15) == 0 ? -(int32_t)(g >> 19 & 1) : (int32_t)(g >> 19) % 7;
        static const u32 offs[4] = { 0, 0x10, 0x40, 4 };
        const u32 off = (g >> 22 & 7) == 0 ? offs[g >> 25 & 3] : 0;
        for (u32 m = 0; m < 6; m++) {
            const u32 h = hsh(seed, 100 + m);
            const u32 M = RMI_LO + 0x3000 + 0x200 * ((h & 15) == 0 && m ? m - 1 : m) + 0x40 + ((g >> 27 & 7) == 0 ? 4 : 0);   /* misaligned now and then (lq) */
            M32(arr + 4 * m) = M - off;
            if ((h & 15) == 0 && m) continue;
            static const u8 tys[8] = { 6, 7, 8, 9, 8, 9, 0, 3 };
            *(volatile u8 *)(uintptr_t)(M + 8) = (h >> 4 & 15) == 0 ? (u8)(h >> 8) : tys[h >> 4 & 7];
            static const u8 cs[8] = { 3, 7, 11, 15, 255, 254, 0, 31 };
            *(volatile u8 *)(uintptr_t)(M + 9) = (h >> 12 & 3) == 0 ? (u8)(h >> 14) : cs[h >> 14 & 7];
            *(volatile uint16_t *)(uintptr_t)(M + 0xA) = (uint16_t)hsh(seed, 200 + m);
            *(volatile uint16_t *)(uintptr_t)(M + 0xC) = (uint16_t)(hsh(seed, 200 + m) >> 16);
            for (u32 k = 0x10; k < 0x120; k += 4) rt_put(M + k, rm_f(hsh(seed, 0x1000 * m + k), 1.0f));
            const u32 h2 = hsh(seed, 300 + m), h3 = hsh(seed, 400 + m);
            for (u32 k = 0; k < 3; k++) rt_put(M + 0x60 + 4 * k, rm_f(hsh(seed, 310 + 4 * m + k), 1000.0f));
            f32 q[4], qn = 0;
            for (u32 k = 0; k < 4; k++) { q[k] = (h2 & 31) == 0 ? 0.0f : rm_f(hsh(seed, 330 + 4 * m + k), 1.0f); qn += q[k] * q[k]; }
            if ((h2 & 31) == 1) for (u32 k = 0; k < 4; k++) q[k] *= 1e-24f;   /* squares underflow: zero norm */
            else if (qn > 0) for (u32 k = 0; k < 4; k++) q[k] /= sqrtf(qn);
            for (u32 k = 0; k < 4; k++) rt_put(M + 0x80 + 4 * k, q[k]);
            for (u32 k = 0; k < 3; k++) rt_put(M + 0x90 + 4 * k, rm_f(hsh(seed, 350 + 4 * m + k), 2.0f));
            rt_put(M + 0xB0, rm_f(h2 >> 5, 1.0f) + 1.0f);
            rt_put(M + 0xB4, (h2 >> 8 & 7) == 0 ? 100.0f : (h2 >> 8 & 31) == 1 ? NaN : rm_f(h2 >> 11, 0.5f) + 0.5f);
            rt_put(M + 0xB8, (h2 >> 16 & 7) == 0 ? 100.0f : (h2 >> 16 & 31) == 1 ? NaN : rm_f(h2 >> 19, 0.5f) + 0.5f);
            *(volatile u8 *)(uintptr_t)(M + 0xBC) = (u8)(h3);
            *(volatile u8 *)(uintptr_t)(M + 0xBD) = (u8)(h3 >> 8);
            *(volatile u8 *)(uintptr_t)(M + 0xBE) = (h3 >> 16 & 15) == 0 ? 255 : (u8)(h3 >> 20) % 9;
            for (u32 k = 0; k < 4; k++) {
                const u32 hk = hsh(seed, 360 + 4 * m + k);
                rt_put(M + 0xC0 + 4 * k, (hk & 31) == 0 ? 0.0f : (hk & 31) == 1 ? 1e-39f : rm_f(hk >> 5, 5.0f) + 5.01f);
                const u32 w = hk >> 10 & 15;
                rt_put(M + 0xD0 + 4 * k, w == 0 ? rm_f(hk >> 14, 1e7f) : w == 1 && k == 2 ? NaN : rm_f(hk >> 14, (h3 >> 24 & 1) ? 50.0f : 2.0f));
                const u32 v = hk >> 20 & 15;
                rt_put(M + 0xE0 + 4 * k, v == 0 ? rm_f(hk >> 4, 1e7f) : v == 1 && k == 0 ? NaN : rm_f(hk >> 4, (h3 >> 25 & 1) ? 40.0f : 1.0f));
            }
            for (u32 s = 0; s < 2; s++) {   /* slots: a position near the current one, energy, packed rotation */
                const u32 hs = hsh(seed, 500 + 2 * m + s);
                for (u32 k = 0; k < 3; k++) rt_put(M + 0xF0 + 0x10 * s + 4 * k, rm_get(M + 0x60 + 4 * k) + ((hs & 3) ? rm_f(hsh(hs, k), 0.5f) : rm_f(hsh(hs, k), 50.0f)));
                rt_put(M + 0xFC + 0x10 * s, (hs >> 2 & 3) == 0 ? NaN : rm_f(hs >> 4, 100.0f) + 100.0f);
                const f32 S = rm_get(0x00819890u), B = rm_get(0x00819880u);
                M32(M + 0x110 + 4 * s) = (hs >> 8 & 3) == 0 ? hsh(hs, 9)
                    : rm_pk(q[0], S, B) | rm_pk(q[1], S, B) << 8 | rm_pk(q[2], S, B) << 16 | rm_pk(q[3], S, B) << 24;
            }
        }
        memcpy(rmS, (void *)(uintptr_t)RMI_LO, RMI_SZ);
        u32 rv[2];
        for (int v = 0; v < 2; v++) {
            memcpy((void *)(uintptr_t)RMI_LO, rmS, RMI_SZ);
            ntr = 0; ncall = 0; h_sp = 0;
            rv[v] = (v ? __wrap_func_005D46C0 : func_005D46C0)(info, step, grav, arr, (u32)n, off, 0x6666u, 0x7777u, 1.5f, 2, 3, 4, 5, 6, 7, -8.5f);
            if (!v) memcpy(rmA, (void *)(uintptr_t)RMI_LO, RMI_SZ);
        }
        n_++;
        if ((rv[0] != rv[1] || memcmp(rmA, (void *)(uintptr_t)RMI_LO, RMI_SZ)) && bad++ < 6) {
            u32 o = 0; while (o < RMI_SZ && rmA[o] == ((u8 *)(uintptr_t)RMI_LO)[o]) o++;
            printf("5D46C0 MISMATCH seed %u n %d off %x: v0 %08x/%08x, mem diff at %08x (%08x/%08x)\n", seed, n, off, rv[0], rv[1],
                   RMI_LO + o, o < RMI_SZ ? ((u32 *)(void *)rmA)[o / 4] : 0, o < RMI_SZ ? M32(RMI_LO + (o & ~3u)) : 0);
        }
    }
    printf("func_005D46C0: %ld batches, %ld mismatches\n", n_, bad);
    return bad != 0;
}

/* ---- func_00636AB0 (translated, the translated 0x5CABB0 with test_cab's getAabb stub for stale AABBs) vs native:
 * 1-40 entities (0 and negative counts too, an entity twice now and then), quantised AABBs with expansion bytes and
 * shifts up to 31, stale ones; the stack allocator fast / slow per block and the frees at the block start; the
 * broadphase lock flag; broadphase / duplicate-removal mocks that add / remove pairs, grow the arrays to owned memory
 * (0x552AF0 frees) or empty them; the task vtable +0x68 result byte; the done byte (null / set); the monitor stream
 * with room at one of its 8 timer sites now and then (the translation's mfc0 trap: both stop there). Compared:
 * memory, the call trace with every register argument (the native's host frame is the translation's: h_frame), v0 ---- */
extern "C" {
u32 func_00636AB0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
u32 __wrap_func_00636AB0(u32, u32, u32, u32, u32, u32, u32, u32, f32, f32, f32, f32, f32, f32, f32, f32);
}
#include <setjmp.h>
#define BUT_LO 0x01060000u
#define BUT_SZ 0x00020000u
static u8 buS[BUT_SZ], buA[BUT_SZ];
static jmp_buf bu_jb;
static u32 bu_mon_at, bu_ncheck, bu_dz, bu_sticky;   /* room after stub call bu_mon_at - 1 (1: at entry); bu_dz: done byte 0 */
static void bu_rec(u32 id, u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3) {
    T(id); T(a0); T(a1); T(a2); T(a3); T(t0); T(t1); T(t2); T(t3);
}
#define BU_REC(id) bu_rec(id, a0, a1, a2, a3, t0, t1, t2, t3)
#define BU_P u32 a0, u32 a1, u32 a2, u32 a3, u32 t0, u32 t1, u32 t2, u32 t3, f32, f32, f32, f32, f32, f32, f32, f32
extern "C" void mips_trap_insn(const char *, const char *) { T(0x7EA9); longjmp(bu_jb, 1); }
static void bu_pairs(u32 arr, u32 h) {   /* a mock's pair output: 0-6 pairs, the array grown to owned memory now and then */
    const u32 cap = M32(arr + 8) & 0x3FFFFFFFu, n = bu_dz ? 1 + h % 6 : h % 7;
    if (n > cap || (h >> 3 & 7) == 0) { M32(arr) = BUT_LO + 0x18000 + (h >> 6 & 0xF) * 0x100; M32(arr + 8) = (h >> 14 & 1) ? 0x10000000u | n : n + (h >> 10 & 3); }   /* bit 28: a negative free size (a2 hi) */
    for (u32 k = 0; k < n; k++) { M32(M32(arr) + 8 * k) = hsh(h, k); M32(M32(arr) + 8 * k + 4) = hsh(h, k + 100); }
    M32(arr + 4) = (h >> 12 & 15) == 0 && !bu_dz ? (u32)-(int32_t)(h >> 16 & 3) : n;
}
static void bu_mon(void) {   /* room in the monitor stream after the chosen stub call, else none */
    if (bu_sticky) return;
    const u32 m = M32(0x00872F68u);
    M32(m + 0xC) = ++bu_ncheck + 1 == bu_mon_at ? BUT_LO + 0x7100 : BUT_LO + 0x7000;
}
static u32 s_bualloc(BU_P) { BU_REC(0xA1C0); bu_mon(); return BUT_LO + 0x10000 + 0x1000 * (++ncall & 7); }
static u32 s_bufree(BU_P) { BU_REC(0xF4E2); bu_mon(); return hsh(++ncall, a1); }
static u32 s_bubp(BU_P) {
    BU_REC(0xB9B9);
    const u32 n = (int32_t)a3 > 40 ? 40 : (int32_t)a3 < 0 ? 0 : a3;
    for (u32 k = 0; k < n; k++) { T(M32(a1 + 4 * k)); for (u32 w = 0; w < 0x20; w += 4) T(M32(a2 + 0x20 * k + w)); }
    const u32 h = hsh(++ncall, 0xB9);
    bu_pairs(t0, h); bu_pairs(t1, h >> 7 ^ 0x5555);
    bu_mon();
    return h;
}
static u32 s_butask(BU_P) {
    BU_REC(0x6868);
    const u32 h = hsh(++ncall, 0x68);
    *(volatile u8 *)(uintptr_t)a0 = (h & 3) == 0 ? 0 : (u8)(h >> 8 | 1);
    bu_mon();
    return h;
}
extern "C" u32 func_006153C0(BU_P) { BU_REC(0x6153C0); bu_mon(); return hsh(++ncall, 1); }
extern "C" u32 func_006153D0(BU_P) { BU_REC(0x6153D0); bu_mon(); return hsh(++ncall, 2); }
extern "C" u32 func_005838C0(BU_P) {
    BU_REC(0x5838C0);
    for (u32 k = 0; k < 2; k++) T(M32(a0 + 4 * k)), T(M32(a1 + 4 * k));
    const u32 h = hsh(++ncall, 3);
    if (bu_dz) { M32(M32(0x00872F68u) + 0xC) = BUT_LO + 0x7100; bu_sticky = 1; return h; }   /* the done-byte wait traps at its timer */
    if ((h & 3) == 0) { M32(a0 + 4) = 0; M32(a1 + 4) = 0; }
    else if ((h & 3) == 1 && (int32_t)M32(a0 + 4) > 0) M32(a0 + 4) -= 1;
    bu_mon();
    return h;
}
static void bu_list(u32 d, u32 n) { for (u32 k = 0; k < 8 && k < n; k++) T(M32(d + 8 * k)), T(M32(d + 8 * k + 4)); }
extern "C" u32 func_005F38D0(BU_P) { BU_REC(0x5F38D0); bu_mon(); return hsh(++ncall, 4); }
extern "C" u32 func_005F38E0(BU_P) { BU_REC(0x5F38E0); bu_mon(); return hsh(++ncall, 5); }
extern "C" u32 func_00583840(BU_P) { BU_REC(0x583840); bu_list(a1, a2); bu_mon(); return hsh(++ncall, 6); }
extern "C" u32 func_00583770(BU_P) { BU_REC(0x583770); bu_list(a1, a2); bu_mon(); return hsh(++ncall, 7); }
extern "C" u32 func_00552AF0(BU_P) { BU_REC(0x552AF0); bu_mon(); return hsh(++ncall, 8); }
int test_bpu(void) {
    long bad = 0, n_ = 0, traps = 0, calls = 0;
    cb_regs = 1;
    const u32 W = BUT_LO, info = BUT_LO + 0x400, bp = BUT_LO + 0x500, vtB = BUT_LO + 0x580, A = BUT_LO + 0x600;
    const u32 vtA = BUT_LO + 0x680, mon = BUT_LO + 0x700, task = BUT_LO + 0x780, vtT = BUT_LO + 0xC00, list = BUT_LO + 0x800;
    const u32 vtS = BUT_LO + 0x900, sh = BUT_LO + 0x940, done = BUT_LO + 0x980;
    for (u32 seed = 1; seed <= 60000; seed++) {
        seedv = seed * 0xC2B2AE3D27D4EB4Full;
        memset((void *)(uintptr_t)BUT_LO, 0, BUT_SZ);
        const u32 g = hsh(seed, 0);
        for (u32 k = 0; k < 4; k++) {   /* 0x5CABB0's quantisation limits */
            *(volatile f32 *)(uintptr_t)(0x0076D750u + 4 * k) = (f32)(int32_t)(200 + hsh(seed, 10 + k) % 800);
            *(volatile f32 *)(uintptr_t)(0x008198A0u + 4 * k) = -(f32)(int32_t)(hsh(seed, 20 + k) % 40);
        }
        rt_put(info + 4, (f32)(int32_t)(hsh(seed, 1) % 9) * 0.25f);
        for (u32 k = 0; k < 4; k++) {
            rt_put(info + 0x20 + 4 * k, (f32)(int32_t)(hsh(seed, 30 + k) % 100) - 50.0f);
            rt_put(info + 0x30 + 4 * k, (f32)(int32_t)(hsh(seed, 40 + k) % 100) - 50.0f);
            rt_put(info + 0x40 + 4 * k, (f32)(int32_t)(1 + hsh(seed, 50 + k) % 16) * 0.5f);
        }
        M32(W + 0x2FC) = (g & 7) == 0 ? 0 : 1 + (g >> 3) % 12;
        M32(W + 0x6C) = info; M32(W + 0x54) = bp; M32(W + 0x58) = BUT_LO + 0xA00;
        M32(W + 0x70) = (g >> 7 & 1) ? BUT_LO + 0xB00 : 0;
        M32(bp) = vtB; M32(bp + 0x10) = (g >> 8 & 3) == 0; M32(vtB + 0x34) = 0x001000C0u;
        M32(0x00872F58u) = A; M32(A) = vtA; M32(vtA + 0x1C) = 0x001000C4u; M32(vtA + 0x20) = 0x001000C8u;
        const u32 cur = BUT_LO + 0x8000;
        M32(A + 0xC) = cur; M32(A + 0x14) = (g >> 10 & 3) == 0 ? cur + 0x10 * (g >> 12 & 3) : BUT_LO + 0x7F00;
        M32(A + 0x18) = cur + ((g >> 14 & 3) == 0 ? 0x20 * (g >> 16 & 15) : 0x4000);
        M32(0x00872F68u) = mon; M32(mon + 4) = BUT_LO + 0x7000; M32(mon + 0xC) = BUT_LO + 0x7000;
        M32(0x00872F64u) = task; M32(task) = vtT; M32(vtT + 0x68) = 0x001000CCu;
        M32(vtS + 0x24) = 0x001000ACu; M32(sh) = vtS;
        const u32 dmode = g >> 20 & 7;
        *(volatile u8 *)(uintptr_t)done = dmode == 1 ? 1 : dmode == 2 ? 0 : 2;
        const int32_t n = (g >> 23 & 15) == 0 ? -(int32_t)(g >> 27 & 1) : (g >> 23 & 15) == 1 ? 40 : (int32_t)(g >> 27) % 12 + 1;
        for (u32 k = 0; k < 40; k++) {
            const u32 h = hsh(seed, 100 + k), e = BUT_LO + 0x1000 + 0x200 * ((h & 15) == 0 && k ? k - 1 : k);
            M32(list + 4 * k) = e;
            if ((h & 15) == 0 && k) continue;
            M32(e + 0x10) = sh;
            for (u32 w = 0x30; w < 0x4C; w += 4) M32(e + w) = (h >> 4 & 3) == 0 ? hsh(h, w) : hsh(h, w) & 0xFFFF;
            if ((h >> 6 & 3) == 0) { M32(e + 0x40) = M32(e + 0x30) >> 1; M32(e + 0x30) |= 0x10000; }   /* stale */
            for (u32 b = 0; b < 3; b++) { *(volatile u8 *)(uintptr_t)(e + 0x3C + b) = (u8)hsh(h, b); *(volatile u8 *)(uintptr_t)(e + 0x4C + b) = (u8)hsh(h, b + 9); }
            *(volatile u8 *)(uintptr_t)(e + 0x3F) = (h >> 8 & 3) == 0 ? (u8)(h >> 10) : (u8)(h >> 10 & 7);
            for (u32 j = 0; j < 4; j++) {
                rt_put(e + 0x130 + 4 * j, (f32)(int32_t)(hsh(h, 200 + j) % 200) - 100.0f);
                rt_put(e + 0x120 + 4 * j, (f32)(int32_t)(hsh(h, 300 + j) % 200) - 100.0f);
                rt_put(e + 0x160 + 4 * j, (f32)(int32_t)(hsh(h, 400 + j) % 20) - 10.0f);
            }
            rt_put(e + 0x17C, (f32)(int32_t)(hsh(h, 500) % 5) * 0.25f);
            rt_put(e + 0x180, (f32)(int32_t)(hsh(h, 501) % 9) * 0.5f);
            M32(e + 0xB8) = 0xE0000000u | k;
        }
        for (u32 k = 0; k < 0x200; k += 4) M32(cur + k) = hsh(seed, 0x9000 + k);   /* stale allocator memory */
        const u32 at = (g >> 28 & 3) == 0 ? 1 + hsh(seed, 7) % 9 : 0;
        memcpy(buS, (void *)(uintptr_t)BUT_LO, BUT_SZ);
        u32 rv[2];
        for (int v = 0; v < 2; v++) {
            memcpy((void *)(uintptr_t)BUT_LO, buS, BUT_SZ);
            M32(0x00872F58u) = A; M32(0x00872F68u) = mon; M32(0x00872F64u) = task;
            ntr = 0; ncall = 0; h_sp = 0; bu_mon_at = dmode == 2 ? 0 : at; bu_ncheck = 0; bu_dz = dmode == 2; bu_sticky = 0;
            if (at == 1 && dmode != 2) M32(mon + 0xC) = BUT_LO + 0x7100;
            if (!setjmp(bu_jb))
                rv[v] = (v ? __wrap_func_00636AB0 : func_00636AB0)(0x1234u, list, (u32)n, W, dmode == 0 ? 0 : done, 0x5555u, 0x6666u, 0x7777u, 1.5f, 2, 3, 4, 5, 6, 7, -8.5f);
            else { rv[v] = 0xDEADu; traps += !v; }
            if (!v) { memcpy(buA, (void *)(uintptr_t)BUT_LO, BUT_SZ); memcpy(trA, tr, ntr * 4); ntrA = ntr; }
        }
        n_++; calls += ncall;
        if ((rv[0] != rv[1] || memcmp(buA, (void *)(uintptr_t)BUT_LO, BUT_SZ) || ntrA != ntr || memcmp(trA, tr, ntr * 4)) && bad++ < 6) {
            u32 o = 0; while (o < BUT_SZ && buA[o] == ((u8 *)(uintptr_t)BUT_LO)[o]) o++;
            u32 k = 0; while (k < ntr && k < ntrA && trA[k] == tr[k]) k++;
            printf("636AB0 MISMATCH seed %u n %d: v0 %08x/%08x trace %u/%u (first diff %u: %08x/%08x), mem diff at %08x (%08x/%08x)\n", seed, n, rv[0], rv[1],
                   ntrA, ntr, k, k < ntrA ? trA[k] : 0, k < ntr ? tr[k] : 0, BUT_LO + o,
                   o < BUT_SZ ? ((u32 *)(void *)buA)[o / 4] : 0, o < BUT_SZ ? M32(BUT_LO + (o & ~3u)) : 0);
        }
    }
    cb_regs = 0;
    printf("func_00636AB0: %ld updates (%ld stub calls, %ld timer traps), %ld mismatches\n", n_, calls, traps, bad);
    return bad != 0;
}
