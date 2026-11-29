#include "common.h"
struct Cnt { s64 use; s64 weak; virtual void v0(); virtual void dispose(); virtual void destroy(); };
struct SC {
    Cnt* pi;
    ~SC() { Cnt* q = pi; if (q) { if (--q->use == 0) { q->dispose(); if (--q->weak == 0) q->destroy(); } } }
};
struct SP { void* px; SC pn; };
struct CO_00992360_00994490 {
    char pad[0xC];
    CO_00992360_00994490(const char* s);
    ~CO_00992360_00994490();
};
struct Loc_00988170 { f32 dt; s32 u4; Loc_00988170() : dt(0), u4(0) {} };
struct E6C_00988170 { u8 p[0x6A]; u8 b6A; u8 p6B; };
class P594_00988170 {
public:
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4();
    virtual void p5(); virtual void p6(); virtual void p7(); virtual void p8(); virtual void p9();
    virtual void p10(); virtual void p11(f32);
    u8 pad[0xF0 - 4]; void* uF0;
};
class O_00988170;
class A90_00988170 {
public:
    virtual void a0(); virtual void a1(); virtual void a2(O_00988170*, f32); virtual void a3(); virtual s32 a4();
};
class O_00988170 {
public:
    u8 p0[0x594]; P594_00988170* p594;
    u8 p1[0x840 - 0x598]; u8 u840[0x994 - 0x840]; u8 u994[0x9A0 - 0x994]; u8 u9A0[0x9F0 - 0x9A0]; u8 u9F0[0xA90 - 0x9F0];
    A90_00988170* pA90; u8 p2[0xAD8 - 0xA94]; u8 uAD8[0xD30 - 0xAD8]; E6C_00988170 arr[7];
    u8 p3[0x5A08 - (0xD30 + 7 * 0x6C)]; f32 f5A08; f32 f5A0C; u8 p4[0x5A18 - 0x5A10]; s32 u5A18; u8 p5[0x5A32 - 0x5A1C]; u8 b5A32;
    u8 p6[0x5B94 - 0x5A33]; s32 u5B94; u8 b5B98; u8 p7[3]; s32 h5B9C;
};
extern "C" void* D_00872F48;
extern "C" s32 D_00872B68;
extern "C" s32 D_00872B6C;
extern "C" s32 D_00872B70;
extern "C" u8 D_00872748;
extern "C" u32 D_0099D2C0[];
extern "C" u8 D_0099D2C4[];
extern "C" char D_007C2DD0[];
extern "C" char D_0099D8F0[];
extern "C" char D_0099D900[];
extern "C" char D_0099D908[];
extern "C" char D_0099D918[];
extern "C" char D_0099D928[];
extern "C" char D_0099D938[];
extern "C" char D_0099D948[];
extern "C" char D_0099D950[];
extern "C" void* func_001ED790(void*, s32, s32);
extern "C" void* func_0016B850(void*);
extern "C" s32 func_009941A0(void*, s32);
extern "C" s32 func_002C5D30(u32 id, const void* a, s32 b, s32 c, f32 d);
extern "C" s32 func_002C5C30(u32 id, s32 a, s32 b, s32 c);
extern "C" void func_00986430(O_00988170*, s32*);
extern "C" void func_0098A9B0(E6C_00988170*, f32, f32);
extern "C" void* func_00164120(void*);
extern "C" SP func_001620C0(void*, const CO_00992360_00994490&, f32);
extern "C" void func_0098A6F0(O_00988170*);
extern "C" void func_0020EF40(void*, void*, f32);
extern "C" void func_0098AE00(E6C_00988170*, void*, f32);
extern "C" void func_00988700(O_00988170*, f32);
extern "C" void func_00279180(O_00988170*);
extern "C" void func_00988920(O_00988170*);
extern "C" void func_009965D0(void*, void*);
extern "C" void func_00161D50(void*, Loc_00988170*);
extern "C" void func_00987F40(O_00988170*);
extern "C" void func_009897D0(O_00988170*, s32);
static inline s32 sndAt(u8 flag, const void* pos) {
    u32 id = D_0099D2C0[0];
    if (flag) return func_002C5D30(id, pos, 1, 0, 500.0f);
    return func_002C5C30(id, 1, 0, 0);
}
extern "C" void func_00988170(O_00988170* o, f32 dt) {
    Loc_00988170 loc;
    loc.dt = dt;
    void* g = func_0016B850(func_001ED790(D_00872F48, 0, 0));
    if (o->h5B9C == -1) o->h5B9C = sndAt(D_0099D2C4[0], D_007C2DD0);
    if (!o->b5B98) {
        if (!func_009941A0(g, D_00872B70)) {
            o->b5B98 = 1;
            func_00986430(o, &o->u5B94);
            E6C_00988170* e = &o->arr[o->u5B94];
            e->b6A = 1;
            func_0098A9B0(e, 1.0f, 0.0f);
            if (func_009941A0(func_00164120(o->uAD8), (s32)D_0099D948)) {
                CO_00992360_00994490 c(D_0099D8F0);
                func_001620C0(o->uAD8, c, 0.0f);
            }
        }
    } else {
        if (func_009941A0(g, D_00872B70) && func_009941A0(g, D_00872B6C)) {
            o->b5B98 = 0;
            o->b5A32 = 0;
            E6C_00988170* e = &o->arr[o->u5B94];
            e->b6A = 0;
        }
        if (!func_009941A0(g, D_00872B6C)) func_0098A6F0(o);
    }
    if (o->p594) {
        f32 h = dt / 2.0f;
        o->p594->p11(h * (o->f5A08 * o->f5A0C));
        func_0020EF40(o->u994, o->u840, h * o->f5A08);
        if (func_009941A0(g, D_00872B70)) {
            f32 k = dt / 60.0f;
            for (u32 i = 0; i < 7; i++) func_0098AE00(&o->arr[i], o->p594->uF0, k);
        }
    }
    func_00988700(o, dt);
    func_00279180(o);
    func_00988920(o);
    s32 st = o->pA90->a4();
    o->pA90->a2(o, dt);
    func_009965D0(o->u9F0, o->u9A0);
    func_00161D50(o->uAD8, &loc);
    func_00987F40(o);
    void* h2 = func_00164120(o->uAD8);
    if (!(func_009941A0(h2, (s32)D_0099D900) && func_009941A0(h2, (s32)D_0099D908) && func_009941A0(h2, (s32)D_0099D938))) {
        switch (o->u5A18) {
        case 0: case 1: case 2: func_009897D0(o, 4); break;
        case 3: case 4: case 5: func_009897D0(o, 4); break;
        case 6: func_009897D0(o, 4); break;
        }
        D_00872748 = 0;
    } else {
        if (func_009941A0(h2, (s32)D_0099D918)) {
            if (!func_009941A0(h2, (s32)D_0099D928)) {
                func_009897D0(o, 6);
                D_00872748 = 0;
            } else if (!func_009941A0(h2, (s32)D_0099D950)) {
                func_009897D0(o, 5);
                D_00872748 = 0;
            } else {
                if (!func_009941A0(g, D_00872B68)) func_009897D0(o, 1);
                else if (!func_009941A0(g, D_00872B6C)) func_009897D0(o, 3);
                else if (!func_009941A0(g, D_00872B70)) func_009897D0(o, 2);
                D_00872748 = 1;
            }
        }
    }
    if (o->pA90->a4() != st) {
        o->pA90->a2(o, dt);
        func_009965D0(o->u9F0, o->u9A0);
    }
}
