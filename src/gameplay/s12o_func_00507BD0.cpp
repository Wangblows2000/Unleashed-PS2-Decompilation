#include "common.h"
struct TEX0 {
    u64 TBP0 : 14; u64 TBW : 6; u64 PSM : 6; u64 TW : 4; u64 TH : 4; u64 TCC : 1; u64 TFX : 2;
    u64 CBP : 14; u64 CPSM : 4; u64 CSM : 1; u64 CSA : 5; u64 CLD : 3;
};
extern "C" u16 func_005017B0(void);
extern "C" u16 func_005017A0(void);
extern "C" u16 func_005017C0(void);
extern "C" void func_005345B0(void* p, s32 a, s32 b, s32 c, s32 d, s32 e);
extern "C" void func_00539240(void* d, s32 tw, s32 th, s32 psm, s32 tbp, u16 w, u16 h);
extern "C" void func_00508250(void* s, void* p);
extern "C" void func_000D6700(void* p);
extern "C" void* func_000D6550(u32 n, s32 a, s32 b, s32 c);
extern "C" s32 func_005076B0(void* s, void* p, void* a, void* b, s32 c, s32 d, s32 e, s32 f, s64 g);
struct Tex {
    char pad0[8];
    u16 fmt;
    u16 hA;
    u16 w;
    u16 h;
    char pad10[8];
    TEX0 tex0;
    char pad20[0x10];
    s32 w30, w34, w38;
    char pad3C[4];
    s32 w40, w44;
    u16 h48, h4A;
    s32 w4C;
};
struct Dst { u32 w0; char pad4[0x34]; TEX0 tex0; };
struct Pal { char pad0[4]; u16 w; u16 h; s32 w8; s32 wC; char pad10[0x20]; };
struct S507BD0 {
    Tex t0;
    Tex t1;
    Dst d0;
    Dst d1;
    Pal pal;
    Dst d2;
    char pad190[0x10];
    s32 r[3];
    void* buf[3];
};
static inline void init(Tex* p, u16 fmt, s32 k) {
    p->w = func_005017B0() << k;
    p->h = func_005017A0();
    p->fmt = fmt;
    p->hA = 0;
    p->w30 = 0; p->w34 = 0; p->w38 = 0;
    p->w40 = 0; p->w44 = 0;
    p->h48 = 1; p->h4A = 1;
    p->w4C = 0x200;
    func_005345B0(p, 0, 0, func_005017C0(), 1, 1);
}
static inline void setup(Dst* d, Tex* p) {
    TEX0 t = p->tex0;
    func_00539240(d, t.TW, t.TH, t.PSM, (u32)t.TBP0 << 8, p->w, p->h);
    d->tex0.CBP = p->tex0.CBP;
    d->tex0.CPSM = p->tex0.CPSM;
    d->tex0.CSM = p->tex0.CSM;
    d->tex0.CSA = p->tex0.CSA;
    d->tex0.CLD = p->tex0.CLD;
}
static inline void* alloc(void*& slot, u32 n) {
    if (slot) { func_000D6700(slot); slot = 0; }
    slot = func_000D6550(n, 0, 0, 0);
    return slot;
}
extern "C" void func_00507BD0(S507BD0* s) {
    init(&s->t0, 0x6009, 0);
    setup(&s->d0, &s->t0);
    Tex* p = &s->t1;
    init(p, 0x6008, 1);
    setup(&s->d1, p);
    s->pal.w = func_005017B0();
    s->pal.h = func_005017A0();
    s->pal.wC = 10;
    s->pal.w8 = 10;
    func_00508250(s, &s->pal);
    alloc(s->buf[0], ((s->d1.w0 >> 4) << 6) + 0x50);
    s->r[0] = func_005076B0(s, s->buf[0], &s->d2, &s->d1, 8, 0, 8, 0, 0);
    alloc(s->buf[1], ((s->d2.w0 >> 3) << 6) + 0x50);
    s->r[1] = func_005076B0(s, s->buf[1], &s->d1, &s->d2, 8, 8, 0, 0, 0);
    alloc(s->buf[2], ((s->d1.w0 >> 4) << 6) + 0x50);
    s->r[2] = func_005076B0(s, s->buf[2], &s->d1, &s->d1, 8, 8, 8, 8, 0);
}
