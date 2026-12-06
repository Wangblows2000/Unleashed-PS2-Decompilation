#include "common.h"
extern "C" void* func_00552A30(void* heap, u32 size, s32 tag);
extern void* D_00872F58;
struct V4 {
    f32 x, y, z, w;
    V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {}
};
#define HEAPNEW static void* operator new(unsigned int n) { void* p = func_00552A30(D_00872F58, n, 0x26); ((u16*)p)[2] = n; return p; }
struct CC_hkpCapsuleShape { u8 raw[0x40]; CC_hkpCapsuleShape(f32 r, const V4& a, const V4& b); HEAPNEW };
struct CC_hkpBoxShape { u8 raw[0x30]; CC_hkpBoxShape(f32 r, const V4& a); HEAPNEW };
struct CC_hkpCylinderShape { u8 raw[0x60]; CC_hkpCylinderShape(f32 a, f32 b, const V4& c, const V4& d); HEAPNEW };
struct CC_hkpSphereShape { u8 raw[0x20]; CC_hkpSphereShape(f32 r); HEAPNEW };
struct CC_001FE690 { u8 b[0x10]; CC_001FE690(); };
struct CC_001FE9D0 { u8 b[0x10]; CC_001FE9D0(s32 a, s32 b); };
struct CC_001FE960 { u8 b[0x10]; CC_001FE960(s32 a); };
struct CC_001FEA90 { u8 b[0x10]; CC_001FEA90(s32 a, s32 b, s32 c); };
extern "C" {
extern char D_00978FE8[];
extern char D_00978FF0[];
extern char D_00978FF8[];
extern char D_00979000[];
extern char D_00979008[];
extern char D_00979018[];
u32 func_001FEE70(const CC_001FE690& a, const void* b);
void func_002F7090(void* p, const char* n, void* sh, u32 m);
void func_002F7280(void* p, void* a, const char* n);
void func_002F7110(void* p, const char* n, void* sh, u32 m);
void func_002F7040(void* p, const char* n, void* sh, u32 m);
void func_002F70D0(void* p, const char* n, void* sh, u32 m);
}
extern "C" void func_00910D50(u8* s) {
    u32 m1 = func_001FEE70(CC_001FE690(), &CC_001FE9D0(0x1B, 0x10));
    V4 a1(-0.5f, -0.5f, 0.0f, 0.0f);
    V4 b1(0.5f, 3.5f, 0.0f, 0.0f);
    func_002F7090(s + 0xAB0, D_00978FE8, new CC_hkpCapsuleShape(1.0f, a1, b1), m1);
    func_002F7280(s + 0xAB0, *(void**)(s + 0x594), D_00978FF0);
    *(s32*)(s + 0x116C) = 0;
    V4 a2(2.0f, 1.5f, 2.0f, 0.0f);
    func_002F7110(s + 0xB40, D_00978FF8, new CC_hkpBoxShape(0.05f, a2), m1);
    *(s32*)(s + 0x1170) = 0;
    u32 m2 = func_001FEE70(CC_001FE690(), &CC_001FE960(0xB));
    V4 a3(-0.2f, 0.0f, 0.0f, 0.0f);
    V4 b3(0.2f, 3.0f, 0.0f, 0.0f);
    func_002F7090(s + 0xC60, D_00979000, new CC_hkpCapsuleShape(0.1f, a3, b3), m2);
    func_002F7280(s + 0xC60, *(void**)(s + 0x594), D_00978FF0);
    *(s32*)(s + 0x1178) = 0;
    u32 m3 = func_001FEE70(CC_001FE690(), &CC_001FEA90(0x1B, 0x10, 0x23));
    V4 a4(0.0f, -1.5f, 0.0f, 0.0f);
    V4 b4(0.0f, 1.5f, 0.0f, 0.0f);
    func_002F7040(s + 0xBD0, D_00979008, new CC_hkpCylinderShape(0.0f, 0.05f, a4, b4), m3);
    *(s32*)(s + 0x1174) = 0;
    u32 m4 = func_001FEE70(CC_001FE690(), &CC_001FE960(0xB));
    func_002F70D0(s + 0xF20, D_00979018, new CC_hkpSphereShape(0.8f), m4);
}
