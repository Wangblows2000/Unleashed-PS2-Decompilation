#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
struct Q { f32 x, y, z, w; };
struct G7B0 { void* m0; char pad[8]; void* mC; };
struct S1E2 { char pad[0xD0]; void* mD0; char pad1[0x40]; void* m114; char pad2[0xCD8]; s32 mDF0; s32 mDF4; s32 mDF8; s32 mDFC; char pad3[4]; s32 mE04; u32 mE08; char pad4[0x4A8]; u8 b12B4; };
extern "C" G7B0 D_0087F7B0;
extern "C" V D_007C2DD0;
extern u32 D_00872F3C;
extern "C" {
void func_001C0040(void* p);
void func_001C0080(void* p);
void func_001C00C0(void* p);
void func_0018E7D0(S1E2* s);
void* func_0016E550(S1E2* s);
V func_001835D0(S1E2* s);
void func_00212E30(void* p, const V& v);
V func_0016DE60(S1E2* s);
void func_00212DD0(void* p, const V& v);
void func_002119A0(void* p, const V& v);
Q func_0016DF10(S1E2* s);
void func_00211690(void* p, const Q& q);
void func_0020F470(void* p, f32 f);
s32 func_001C3CA0(void* p, s32 a, s32 b, f32 f);
void func_001C3D70(void* p, f32 f, f32 g, s32 a);
s32 func_0010D340(void* p);
s32 func_0010CE10(void* a, void* b);
s32 func_00184920(S1E2* s);
void func_0018E940(S1E2* s, f32 f);
void func_0018E9D0(S1E2* s);
s32 func_00167510(void* a, u32* out, f32* scale, s32 id);
u32 func_001E98B0(u32 h);
void func_001E5760(S1E2* s);
void func_001E5870(S1E2* s);
void func_001E5440(S1E2* s);
}
extern "C" void func_001E2C20(S1E2* s) {
    void* d = s->mD0;
    func_001C0040(d);
    func_001C0080(d);
    func_001C00C0(d);
    func_0018E7D0(s);
    void* p = func_0016E550(s);
    if (p) {
        func_00212E30(p, func_001835D0(s));
        func_00212DD0(p, func_0016DE60(s));
        func_002119A0(p, D_007C2DD0);
        func_00211690(p, func_0016DF10(s));
        func_0020F470(p, 0.1f);
    }
    if (s->b12B4) {
        if (!func_001C3CA0(d, 1, 1, 0.0f)) func_001C3D70(d, 0.0f, 0.0f, 1);
    } else {
        func_001C3D70(d, 0.0f, 0.0f, 1);
    }
    if (func_0010D340(&D_0087F7B0) && !func_0010CE10(D_0087F7B0.m0, D_0087F7B0.mC)) {
        func_001C3CA0(d, 1, 1, 0.0f);
    }
    if (func_00184920(s)) func_0018E940(s, 0.1f);
    func_0018E9D0(s);
    s->mDF0 = s->mDF8;
    s->mDF4 = 0;
    s->mDFC = 0;
    s->mE04 = 0;
    u32 h;
    f32 scale;
    u32 v;
    if (func_00167510(s->m114, &h, &scale, 0x135)) {
        v = (u32)(scale * (f32)func_001E98B0(h));
    } else {
        v = D_00872F3C;
    }
    s->mE08 = v;
    func_001E5760(s);
    func_001E5870(s);
    func_001E5440(s);
}
