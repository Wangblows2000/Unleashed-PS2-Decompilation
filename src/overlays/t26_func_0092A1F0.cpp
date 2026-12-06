/* t26: ENM_NIGH 0x0092A1F0, 420 bytes. Enemy setup: initialise sub-systems, timers and slot ids, configure the motion blender at +0xB00, create the sensor sphere and register the trigger at +0xFD0; roles TENTATIVE. */
#include "common.h"
struct Q { u8 b[16]; };
extern "C" void* D_00872F58;
extern "C" u8 D_0097BBB0[];
extern "C" u8 D_0097BBC8[];
extern "C" u8 D_0097BB28[];
extern "C" void func_001F7BD0(u8* s, s32 a, s32 b);
extern "C" void func_00929780(u8* s);
extern "C" void func_009299C0(u8* s);
extern "C" void func_00929FB0(u8* s);
extern "C" void func_00921100(u8* s);
extern "C" u8* func_002EF640();
extern "C" void func_00278A30(u8* s, f32 v);
extern "C" void func_0092AE20(u8* s, s32 a);
extern "C" f32 func_00922CC0(u8* s, f32 a, f32 b);
extern "C" void func_0029BBE0(void* p, s32 a);
extern "C" void func_0029BC90(void* p, s32 a);
extern "C" void func_0029BC70(void* p, s32 a);
extern "C" void* func_001FE690(Q* q);
extern "C" void* Bitset128_ConstructWithBit(Q* q, s32 a);
extern "C" s32 func_001FEE70(void* a, void* b);
extern "C" void* func_00552A30(void* h, s32 a, s32 b);
extern "C" void* hkpSphereShape_Construct(void* m, f32 r);
extern "C" void func_002F70D0(void* t, void* d, void* m, s32 k);
extern "C" void func_002F72F0(void* t, s32 a, u8* o);
extern "C" void func_002F7280(void* t, void* n, void* d);
extern "C" void func_0092AC70(u8* s, void* d);
extern "C" void func_0092A1F0(u8* s) {
    func_001F7BD0(s, 2, 0x010003E8);
    func_00929780(s);
    func_009299C0(s);
    func_00929FB0(s);
    func_00921100(s);
    func_00278A30(s, *(f32*)(func_002EF640() + 0x24));
    func_0092AE20(s, 0);
    *(s32*)(s + 0x1060) = 2;
    *(s32*)(s + 0x10B0) = 0;
    *(f32*)(s + 0x10B8) = func_00922CC0(s, *(f32*)(s + 0xA20), *(f32*)(s + 0xA1C));
    *(u8*)(s + 0x10BC) = 0;
    *(s32*)(s + 0x10C0) = 0;
    *(s32*)(s + 0x10B4) = 0;
    *(f32*)(s + 0xD58) = func_00922CC0(s, *(f32*)(s + 0xA04), *(f32*)(s + 0xA08));
    for (u32 i = 0; i < 3; i++) *(s32*)(s + 0x10A4 + i * 4) = -1;
    *(s32*)(s + 0x10A0) = -1;
    func_0029BBE0(s + 0xB00, 1);
    func_0029BC90(s + 0xB00, 3);
    func_0029BC70(s + 0xB00, 3);
    Q q0; void* x = func_001FE690(&q0);
    Q q1; s32 k = func_001FEE70(x, Bitset128_ConstructWithBit(&q1, 0x10));
    void* m = func_00552A30(D_00872F58, 0x20, 0x26);
    *(u16*)((u8*)m + 4) = 0x20;
    if (m != 0) {
        m = hkpSphereShape_Construct(m, 0.85f);
    }
    func_002F70D0(s + 0xFD0, D_0097BBB0, m, k);
    func_002F72F0(s + 0xFD0, 0, s);
    func_002F7280(s + 0xFD0, *(void**)(s + 0x594), D_0097BBC8);
    func_0092AC70(s, D_0097BB28);
}
