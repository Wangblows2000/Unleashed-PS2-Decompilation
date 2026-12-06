/* t12: ENM_NIGH 0x0091C1D0, 392 bytes. Initialise the enemy: set its type, build sub-parts, read the tuning node (resource 0x27), set up timers and the collision sphere registered at +0xFD0, then enter the start state; roles TENTATIVE. */
#include "common.h"
struct Nd91C1D0 { u8 pad[0x24]; f32 a24; };
struct B16 { u8 b[16]; };
struct CO_000FE1A0_000FD0C0 {
    u8 pad0[0x14];
    s32 unk14;
    u8 pad18[0x18];
    CO_000FE1A0_000FD0C0(void* n);
    ~CO_000FE1A0_000FD0C0();
};
extern "C" {
extern void* D_008732BC;
extern void* D_00872F58;
extern u8 D_00979FD8[];
extern u8 D_00979F58[];
void func_001F7BD0(u8* self, s32 a, s32 b);
void func_0091BA00(u8* self);
void func_0091BC40(u8* self);
void* func_001F7C90(s32 a, s32 b);
void* func_000FDA10(void* n, s32 i);
void func_002EF9C0(void* p, s32 a);
void func_00921100(u8* self);
Nd91C1D0* func_002EF9B0();
void func_00278A30(u8* self, f32 a);
void func_0091D960(u8* self, s32 a);
f32 func_00922CC0(u8* self, f32 a, f32 b);
void func_0029BBE0(void* p, s32 a);
void func_0029BC90(void* p, s32 a);
void func_0029BC70(void* p, s32 a);
void* func_001FE690(B16*);
void* Bitset128_ConstructWithBit(B16*, s32);
s32 func_001FEE70(void*, void*);
void* func_00552A30(void*, s32, s32);
void* hkpSphereShape_Construct(void* p, f32 r);
void func_002F70D0(void* d, void* a, void* b, s32 c);
void func_002F72F0(void* d, s32 a, void* o);
void func_0091CB80(u8* self, void* a);
}
inline s32 GetK() {
    B16 t40;
    B16 t30;
    void* a = func_001FE690(&t40);
    void* b = Bitset128_ConstructWithBit(&t30, 0x10);
    return func_001FEE70(a, b);
}
inline void* MakeShape() {
    void* m = func_00552A30(D_00872F58, 0x20, 0x26);
    *(u16*)((u8*)m + 4) = 0x20;
    if (m != 0) {
        m = hkpSphereShape_Construct(m, 1.0f);
    }
    return m;
}
extern "C" void func_0091C1D0(u8* self) {
    func_001F7BD0(self, 2, 0x10003E8);
    func_0091BA00(self);
    func_0091BC40(self);
    {
        CO_000FE1A0_000FD0C0 t(func_000FDA10(func_000FDA10(func_001F7C90(1, 0x27), 4), 0));
        func_002EF9C0(D_008732BC, t.unk14);
    }
    func_00921100(self);
    func_00278A30(self, func_002EF9B0()->a24);
    func_0091D960(self, 0);
    *(f32*)(self + 0xD58) = func_00922CC0(self, *(f32*)(self + 0xA04), *(f32*)(self + 0xA08));
    *(s32*)(self + 0x1064) = -1;
    func_0029BBE0(self + 0xB00, 1);
    func_0029BC90(self + 0xB00, 3);
    func_0029BC70(self + 0xB00, 3);
    s32 k = GetK();
    func_002F70D0(self + 0xFD0, D_00979FD8, MakeShape(), k);
    func_002F72F0(self + 0xFD0, 0, self);
    func_0091CB80(self, D_00979F58);
}
