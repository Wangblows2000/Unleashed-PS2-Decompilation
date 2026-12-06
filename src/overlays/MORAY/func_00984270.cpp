#include "common.h"
struct U { u8 p0[4]; s16 h4; };
struct Q { u8 b[16]; };
struct V4 { f32 x, y, z, w; };
struct S { u8 p0[0xB60]; void* wB60; void* wB64; u8 p1[8]; u8 uB70[16]; };
extern "C" void* D_00872F58;
extern "C" void* D_00872F94;
extern "C" void* D_00872F48;
extern f32 D_008711E0;
extern "C" void* func_001FE690(Q*);
extern "C" void* Bitset128_ConstructWithBit(Q*, s32);
extern "C" void* func_001FEF90(void*, void*, void*);
extern "C" void* func_00552A30(void*, s32, s32);
extern "C" void* hkpCylinderShape_Construct(void*, V4*, V4*, f32, f32);
extern "C" void* operator new(unsigned int);
extern "C" void* CShapeCollision_Construct(void*, void*, void*);
extern "C" void func_001ECFB0(void*, void*);
extern char D_007C2DE0[];
extern "C" void func_001FA490(void*, const void*);
extern "C" void func_00984370(S*);
extern "C" void func_00984270(S* s) {
    Q a;
    void* x = func_001FE690(&a);
    Q b;
    void* y = func_001FEF90(D_00872F94, x, Bitset128_ConstructWithBit(&b, 0x10));
    U* u = (U*)func_00552A30(D_00872F58, 0x60, 0x26);
    u->h4 = 0x60;
    void* p = u;
    if (u) {
        V4 v40;
        V4 v30;
        v40.y = 10.0f;
        v40.x = 0.0f;
        v40.z = 0.0f;
        v40.w = 0.0f;
        v30.x = 0.0f;
        v30.y = 0.0f;
        v30.z = 0.0f;
        v30.w = 0.0f;
        p = hkpCylinderShape_Construct(u, &v30, &v40, 18.0f, D_008711E0);
    }
    s->wB60 = p;
    void* n = ::operator new(0x44);
    if (n) n = CShapeCollision_Construct(n, s->wB60, y);
    s->wB64 = n;
    func_001ECFB0(D_00872F48, s->wB64);
    func_001FA490(s->uB70, D_007C2DE0);
    func_00984370(s);
}
