#include "common.h"
struct V4 { f32 x, y, z, w; V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
extern "C" void* D_00872F58;
extern "C" void* func_00552A30(void* heap, u32 n, s32 tag);
struct Obj {
    void* operator new(unsigned int n) {
        void* p = func_00552A30(D_00872F58, n, 0x26);
        *(u16*)((u8*)p + 4) = n;
        return p;
    }
};
struct CC_hkpCapsuleShape : Obj { char b[0x40]; CC_hkpCapsuleShape(const V4& a, const V4& c, f32 k); };
struct CC_hkpCylinderShape : Obj { char b[0x60]; CC_hkpCylinderShape(const V4& a, const V4& c, f32 k, f32 m); };
struct CC_001FE690 { char b[0x10]; CC_001FE690(); };
struct CC_001FE960 { char b[0x10]; CC_001FE960(s32 n); };
extern "C" {
extern u8 D_00972C08[];
extern u8 D_00972C18[];
extern u8 D_00972C28[];
extern u8 D_00972C38[];
extern u8 D_00972C48[];
extern u8 D_00972C58[];
extern u8 D_00972C60[];
extern u8 D_00971990[];
void func_001F7BD0(void* o, s32 a, s32 b);
void func_008D4910(void* o, s32 a);
void func_0029BBE0(void* p, s32 a);
void func_0029BC90(void* p, s32 a);
void func_0029BC70(void* p, s32 a);
void func_00279180(void* o);
void func_008D2090(void* o);
u8* func_002ED320();
void func_00278B10(void* o, f32 x, f32 y, f32 z);
s32 func_001FEE70(const CC_001FE690& a, const CC_001FE960& b);
void func_002F7090(void* p, void* name, void* q, s32 m);
void func_002F7040(void* p, void* name, void* q, s32 m);
void func_002F7280(void* p, s32 h, void* name);
void func_002F72F0(void* p, s32 a, void* o);
void func_008D4480(void* o);
void func_000D2990(void* p, void* o, s32 a, void* q, s32 b);
void func_00278A30(void* o, f32 k);
}
extern "C" void func_008D07D0(u8* o) {
    func_001F7BD0(o, 2, 0x10003E8);
    func_008D4910(o, 0);
    func_0029BBE0(o + 0xC08, 1);
    func_0029BC90(o + 0xC08, 3);
    func_0029BC70(o + 0xC08, 3);
    func_00279180(o);
    func_008D2090(o);
    f32 s = *(f32*)(o + 0x9D4) * *(f32*)(func_002ED320() + 0xC);
    func_00278B10(o, s, s, s);
    s32 m = func_001FEE70(CC_001FE690(), CC_001FE960(0x10));
    {
        V4 a(-0.25f, -0.2f, 0.0f, 0.0f);
        V4 b(0.25f, -0.2f, 0.0f, 0.0f);
        func_002F7090(o + 0xE70, D_00972C08, new CC_hkpCapsuleShape(a, b, 0.3f), m);
        func_002F7280(o + 0xE70, *(s32*)(o + 0x594), D_00972C18);
    }
    {
        V4 a(-0.25f, -0.2f, 0.0f, 0.0f);
        V4 b(0.25f, -0.2f, 0.0f, 0.0f);
        func_002F7090(o + 0xDE0, D_00972C28, new CC_hkpCapsuleShape(a, b, 0.3f), m);
        func_002F7280(o + 0xDE0, *(s32*)(o + 0x594), D_00972C38);
    }
    {
        V4 a(0.0f, 0.0f, 0.6f, 0.0f);
        V4 b(0.0f, 0.0f, -0.2f, 0.0f);
        func_002F7090(o + 0xF00, D_00972C48, new CC_hkpCapsuleShape(a, b, 0.5f), m);
        func_002F7280(o + 0xF00, *(s32*)(o + 0x594), D_00972C58);
    }
    m = func_001FEE70(CC_001FE690(), CC_001FE960(0x23));
    {
        f32 y = *(f32*)(func_002ED320() + 0x9C);
        f32 y2 = *(f32*)(func_002ED320() + 0xA0);
        V4 a(0.0f, y, 0.0f, 0.0f);
        V4 b(0.0f, y2, 0.0f, 0.0f);
        func_002F7040(o + 0xF90, D_00972C60, new CC_hkpCylinderShape(a, b, 1.0f, 0.05f), m);
        func_002F72F0(o + 0xF90, 0, o);
    }
    func_008D4480(o);
    func_000D2990(o + 0x1110, o, 4, D_00971990, 0);
    if (*(s32*)(o + 0x9E8) == 0) {
        if (*(s32*)(o + 0xA00) == 0) {
            func_00278A30(o, *(f32*)(func_002ED320() + 0x74));
        } else {
            func_00278A30(o, *(f32*)(func_002ED320() + 0x78));
        }
    } else {
        if (*(s32*)(o + 0xA00) == 0) {
            func_00278A30(o, *(f32*)(func_002ED320() + 0xB0));
        } else {
            func_00278A30(o, *(f32*)(func_002ED320() + 0xB4));
        }
    }
}
