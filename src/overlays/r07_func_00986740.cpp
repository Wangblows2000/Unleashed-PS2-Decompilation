#include "common.h"
struct V4 { f32 x; f32 y; f32 z; s32 w; V4(f32 a, f32 b, f32 c) : x(a), y(b), z(c), w(0) {} };
struct W { u8 b[0x10]; };
struct F16 { u8 b[0x10]; };
struct R { u8 p[0x70]; f32 x70; f32 y70; f32 z70; u8 p7C[8]; f32 x; f32 y; f32 z; };
struct S {
    u8 p0[0x4D0]; u8 u4D0[0x594 - 0x4D0]; void* u594; u8 p598[0xD10 - 0x598];
    u8 uD10[0x100]; u8 uE10[0x100]; s32 uF10; u8 pF14[0xC]; u8 uF20[0x40]; void* uF60; s32 uF64;
};
extern "C" u8 D_0099CEA8[];
extern "C" u8 D_0099CEB8[];
extern "C" u8 D_0099D538[];
extern "C" const char* const D_0099CFB8[];
extern "C" void* D_00872F58;
extern "C" void func_0023AD20(S*);
extern "C" void func_00986A30(S*, u8*, u8*);
extern "C" F16* func_001FE7A0(F16*, s32, s32);
extern "C" F16* func_001FEA90(F16*, s32, s32, s32);
extern "C" s32 func_001FEE70(F16*, F16*);
extern "C" s32 func_0039CCA0(void*, u8*);
extern "C" R* func_0039CD50(void*, s32);
extern "C" void func_0039CCB0(void*, s32, u8*, u8*);
extern "C" void func_001FA0D0(u8*, f32, f32, f32);
extern "C" void* func_00552A30(void*, s32, s32);
extern "C" void* hkpBoxShape_Construct(void*, V4*, f32);
extern "C" void func_00993B40(W*, const char*);
extern "C" s32 func_0023AD70(S*, W*, void*, s32, u8*);
extern "C" void func_009968C0(W*, s32);
extern "C" void func_0023B100(S*, s32, s32, s32);
static inline void* Alloc() {
    void* m = func_00552A30(D_00872F58, 0x30, 0x26);
    *(u16*)((u8*)m + 4) = 0x30;
    return m;
}
static inline s32 Mask() {
    F16 a, b;
    F16* pa = func_001FE7A0(&a, 0x12, 0x13);
    return func_001FEE70(pa, func_001FEA90(&b, 0x10, 0x13, 0x12));
}
extern "C" void func_00986740(S* s) {
    W w;
    func_0023AD20(s);
    func_00986A30(s, D_0099CEA8, s->uD10);
    func_00986A30(s, D_0099CEB8, s->uE10);
    s32 k = Mask();
    s->uF10 = func_0039CCA0(s->u594, D_0099D538);
    R* r = func_0039CD50(s->u594, s->uF10);
    V4 v(1.25f * r->x, 1.25f * r->y, 5.0f * r->z);
    func_0039CCB0(s->u594, s->uF10, s->uF20, s->u4D0);
    func_001FA0D0(s->uF20, r->x70, r->y70, r->z70);
    void* m = Alloc();
    if (m) m = hkpBoxShape_Construct(m, &v, 0.05f);
    s->uF60 = m;
    func_00993B40(&w, D_0099CFB8[0]);
    s->uF64 = func_0023AD70(s, &w, s->uF60, k, s->uF20);
    func_009968C0(&w, -1);
    func_0023B100(s, 1, s->uF64, 0);
}
