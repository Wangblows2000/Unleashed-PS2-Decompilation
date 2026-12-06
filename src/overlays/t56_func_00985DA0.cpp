#include "common.h"
struct CO_00992360_00994490 {
    char pad[0xC];
    CO_00992360_00994490(const char* s);
    ~CO_00992360_00994490();
};
struct M { u8 b[0x40]; };
struct V4_00985DA0 {
    f32 x, y, z, w;
    V4_00985DA0(f32 a, f32 b, f32 c) : x(a), y(b), z(c), w(0.0f) {}
} __attribute__((aligned(16)));
extern "C" void* D_00872F58;
extern "C" void* func_00552A30(void*, unsigned int, s32);
struct HkObj_00985DA0 {
    u32 u0; u16 size; u16 u6;
    void* operator new(unsigned int n) {
        HkObj_00985DA0* p = (HkObj_00985DA0*)func_00552A30(D_00872F58, n, 0x26);
        p->size = n;
        return p;
    }
};
struct CC_hkpSphereShape : HkObj_00985DA0 { u8 p[0x20 - 8]; CC_hkpSphereShape(f32 r); };
struct CC_hkpCapsuleShape : HkObj_00985DA0 { u8 p[0x40 - 8]; CC_hkpCapsuleShape(const V4_00985DA0& a, const V4_00985DA0& b, f32 r); };
struct CC_001FE860 { u32 w[4]; CC_001FE860(s32, s32, s32); };
struct CC_001FE7A0 { u32 w[4]; CC_001FE7A0(s32, s32); };
struct CC_001FE6E0 { u32 w[4]; CC_001FE6E0(); };
extern "C" void* func_001FEE70(const void*, const void*);
struct O_00985DA0 {
    u8 p0[0x4D0]; M m4D0; u8 p1[0x594 - 0x510]; void* u594;
    u8 p2[0xB30 - 0x598]; CC_hkpSphereShape* pB30[7]; s32 hB4C[7]; u8 p3[0xB70 - 0xB68]; M mB70[7];
    u8 p4[0x1024 - 0xD30]; CC_hkpCapsuleShape* p1024[3]; s32 h1030[3];
};
extern "C" const u32 D_0099D1E0[];
extern "C" const u32 D_0099D1E8[];
extern "C" const char* const D_0099D600[];
extern "C" const char* D_0099D750[];
extern "C" void func_0023AD20(O_00985DA0*);
extern "C" void func_0039CCF0(void*, const char*, M*, M*);
extern "C" s32 func_0023AD70(O_00985DA0*, const CO_00992360_00994490&, void*, void*, M*);
extern "C" void func_001FA490(M*, const M*);
extern "C" void func_0023B0A0(O_00985DA0*, s32);
extern "C" void func_0023B0D0(O_00985DA0*, s32);
extern "C" void func_00985DA0(O_00985DA0* o) {
    M m;
    func_0023AD20(o);
    void* info = func_001FEE70(&CC_001FE860(0x12, 0x13, 0x20), &CC_001FE6E0());
    for (u32 i = 0; i < 7; i++) {
        o->pB30[i] = new CC_hkpSphereShape((f32)(i != 6 ? D_0099D1E0[0] : D_0099D1E8[0]));
        const char* name = D_0099D600[i];
        func_0039CCF0(o->u594, name, &m, &o->m4D0);
        o->hB4C[i] = func_0023AD70(o, CO_00992360_00994490(name), o->pB30[i], info, &m);
        func_001FA490(&o->mB70[i], &m);
    }
    u32 j;
    void* info2 = func_001FEE70(&CC_001FE7A0(0x12, 0x13), &CC_001FE6E0());
    o->p1024[0] = new CC_hkpCapsuleShape(V4_00985DA0(0.0f, 0.0f, -50.0f), V4_00985DA0(0.0f, 500.0f, -50.0f), 50.0f);
    o->p1024[1] = new CC_hkpCapsuleShape(V4_00985DA0(-10.0f, 23.0f, 0.0f), V4_00985DA0(-60.0f, -33.0f, -150.0f), 70.0f);
    o->p1024[2] = new CC_hkpCapsuleShape(V4_00985DA0(-10.0f, 23.0f, 0.0f), V4_00985DA0(-60.0f, -33.0f, 150.0f), 70.0f);
    for (j = 0; j < 3; j++) {
        const char* name = D_0099D750[j];
        func_0039CCF0(o->u594, name, &m, &o->m4D0);
        o->h1030[j] = func_0023AD70(o, CO_00992360_00994490(name), o->p1024[j], info2, &m);
    }
    func_0023B0A0(o, 1);
    func_0023B0D0(o, 1);
}
