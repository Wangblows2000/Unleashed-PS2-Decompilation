// Family template: state helper (state, owner): state+4=0; owner+@N0@=0; func_00278B10(owner, f32 +0x510,+0x514,+0x518);
// func_@A0@(owner,@N1@,0); func_@A1@(owner); owner u8 +@N2@=1; owner f32 +0x524 += 5.0f; owner words +0xCC0,+0xCC4,
// +0xCC8 = 0; owner u8 +@N3@=0; func_@A2@(owner); owner u8 +0xA0C,+0xA0D,+0xA1F = 1. TENTATIVE roles. 152 bytes.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" {
void func_00278B10(void* o, f32 x, f32 y, f32 z);
void func_@A0@(void* o, s32 a, s32 b);
void func_@A1@(void* o);
void func_@A2@(void* o);
}
extern "C" void func_@SELF@(u32* self, u8* o) {
    self[1] = 0;
    *(u32*)(o + @N0@) = 0;
    func_00278B10(o, *(f32*)(o + 0x510), *(f32*)(o + 0x514), *(f32*)(o + 0x518));
    func_@A0@(o, @N1@, 0);
    func_@A1@(o);
    o[@N2@] = 1;
    *(f32*)(o + 0x524) = *(f32*)(o + 0x524) + 5.0f;
    *(u32*)(o + 0xCC0) = 0;
    *(u32*)(o + 0xCC4) = 0;
    *(u32*)(o + 0xCC8) = 0;
    o[@N3@] = 0;
    func_@A2@(o);
    o[0xA0C] = 1;
    o[0xA0D] = 1;
    o[0xA1F] = 1;
}
