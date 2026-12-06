#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
struct CO_000FE1A0_000FD0C0 {
    char pad[0x14]; s32 u14; char pad2[0x18];
    CO_000FE1A0_000FD0C0(void* p);
    ~CO_000FE1A0_000FD0C0();
};
class CC_001FE730 { public: char pad[0x10]; CC_001FE730(s32 n); };
class CC_001FE960 { public: char pad[0x10]; CC_001FE960(s32 n); };
extern "C" void* func_00552A30(void* heap, unsigned int n, s32 a);
extern "C" void* D_00872F58;
class CC_hkpSphereShape {
public:
    char pad[0x20];
    CC_hkpSphereShape(f32 f);
    void* operator new(unsigned int n) {
        u8* p = (u8*)func_00552A30(D_00872F58, n, 0x26);
        *(u16*)(p + 4) = n;
        return p;
    }
};
struct G8FAF00 { u8 p0[0x28]; f32 u28; };
extern "C" s32 D_008732BC;
extern "C" char D_00976B08[];
extern "C" char D_00976B18[];
extern "C" const char* D_00976A28[];
extern "C" u8 D_007C2DD0[];
extern "C" void func_001F7BD0(void* o, s32 a, s32 b);
extern "C" void func_008FA8F0(void* o);
extern "C" void func_008FAA90(void* o);
extern "C" void* func_001F7C90(s32 a, s32 b);
extern "C" void* func_000FDA10(void* p, s32 a);
extern "C" void func_002EEE10(s32 a, s32 b);
extern "C" s32 func_001FEE70(const CC_001FE730& a, const CC_001FE960& b);
extern "C" void func_002F70D0(void* p, const char* n, CC_hkpSphereShape* q, s32 f);
extern "C" void func_002F72F0(void* p, s32 a, void* o);
extern "C" void func_002F7280(void* p, s32 a, const char* n);
extern "C" void func_008DEFC0(void* o, s32 a);
extern "C" G8FAF00* func_002EEE00();
extern "C" void func_00278A30(void* o, f32 f);
extern "C" f32 func_008E0170(void* o, f32 a, f32 b);
extern "C" CVector_ENM_NIGH func_008D0250(void* a, const void* b);
extern "C" void func_00278400(void* o, void* p, void* a, void* b, f32 f);
extern "C" void func_008FBD00(void* o, const char* s);
extern "C" void func_008FAF00(u8* o) {
    func_001F7BD0(o, 2, 0x10003E8);
    func_008FA8F0(o);
    func_008FAA90(o);
    func_002EEE10(D_008732BC, CO_000FE1A0_000FD0C0(func_000FDA10(func_000FDA10(func_001F7C90(1, 0x21), 4), 0)).u14);
    s32 f = func_001FEE70(CC_001FE730(3), CC_001FE960(0x10));
    func_002F70D0(o + 0xCF0, D_00976B08, new CC_hkpSphereShape(1.0f), f);
    func_002F72F0(o + 0xCF0, 0, o);
    func_002F7280(o + 0xCF0, *(s32*)(o + 0x594), D_00976B18);
    if (*(s32*)(o + 0x9F0) == 1 || *(s32*)(o + 0x9F0) == 3) func_008DEFC0(o, *(s32*)(o + 0xA14));
    func_00278A30(o, func_002EEE00()->u28);
    *(f32*)(o + 0xC84) = func_008E0170(o, *(f32*)(o + 0xA00), *(f32*)(o + 0xA04));
    *(f32*)(o + 0xC88) = *(f32*)(o + 0xA10);
    *(s32*)(o + 0xD90) = 0;
    {
        CVector_ENM_NIGH t = func_008D0250(o + 0xD80, D_007C2DD0);
    }
    *(s32*)(o + 0xD94) = 0;
    func_00278400(o, o, o + 0x520, o + 0x530, *(f32*)(o + 0x9FC));
    func_008FBD00(o, *(const char**)(o + 0xA4C) = D_00976A28[0]);
}
