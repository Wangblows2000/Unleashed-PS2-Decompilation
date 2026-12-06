#include "common.h"
// Constructor (TENTATIVE): base NNObject_Construct, vptr D_00851800, counters/handles cleared, two 4-entry
// handle arrays set to -1, vector member at +0xA0 (vptr D_0084A2C0 at +0xAC) initialised by
// func_001F94C0 and func_000DB420(.., D_007C2DD0), colour at +0xB0 copied from D_007C2DC0.
extern "C" u8 D_00851800[];
extern "C" u8 D_0084A2C0[];
extern "C" f32 D_007C2DC0[4];
extern "C" u8 D_007C2DD0[];
extern "C" void NNObject_Construct(void* p);
extern "C" void func_001F94C0(void* p);
extern "C" void func_000DB420(void* r, void* a, void* b);
struct T85H_0025DEB0 { char pad0[0x4C]; s32 a[4]; char pad5C[8]; s32 b[4]; };
extern "C" char* NNhkMotionObject_Construct(char* self) {
    u32 tmp[4];
    NNObject_Construct(self);
    *(u8**)(self + 0) = D_00851800;
    *(s32*)(self + 0x1C) = 0;
    *(s32*)(self + 0x20) = 8;
    *(u8**)(self + 0xAC) = D_0084A2C0;
    func_001F94C0(self + 0xA0);
    *(s32*)(self + 0x28) = 0;
    *(s32*)(self + 0x2C) = 0;
    *(s32*)(self + 0x30) = 0;
    *(s32*)(self + 0x34) = 0;
    *(s32*)(self + 0x38) = 0;
    *(s32*)(self + 0x3C) = 0;
    *(s32*)(self + 0x40) = 0;
    *(s32*)(self + 0x44) = 0;
    *(s32*)(self + 0x48) = -1;
    *(s32*)(self + 0x5C) = 0;
    *(s32*)(self + 0x74) = 0;
    *(s32*)(self + 0x78) = 8;
    for (s32 i = 0; i < 4; i++) {
        ((T85H_0025DEB0*)self)->a[i] = -1;
        ((T85H_0025DEB0*)self)->b[i] = -1;
    }
    *(s32*)(self + 0x60) = 0;
    *(s32*)(self + 0x84) = 0;
    *(s32*)(self + 0x7C) = 0;
    *(s32*)(self + 0x80) = 0;
    *(s16*)(self + 0x8C) = 0;
    *(f32*)(self + 0x88) = 0.1f;
    func_000DB420(tmp, self + 0xA0, D_007C2DD0);
    tmp[3] = (u32)D_0084A2C0;
    *(f32*)(self + 0xB0) = D_007C2DC0[0];
    *(f32*)(self + 0xB4) = D_007C2DC0[1];
    *(f32*)(self + 0xB8) = D_007C2DC0[2];
    *(f32*)(self + 0xBC) = D_007C2DC0[3];
    self[0x8F] = 0;
    *(s32*)(self + 0x90) = 0;
    *(s32*)(self + 0x24) = 0;
    return self;
}
/* NNhkMotionObject_Construct was func_0025DEB0 (address 0x0025DEB0); evidence: analysis/naming/names.csv */
