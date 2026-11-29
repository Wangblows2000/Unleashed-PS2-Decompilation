#include "common.h"
extern "C" void func_00265B20(void* self, s32 size, u32 flags, void* arg);
struct T18Params930F30 { u32 w[13]; f32 f13; u32 w14[18]; };
struct CC_00931040 { u8 raw[0xB40]; CC_00931040(const T18Params930F30& p); };
extern "C" CC_00931040* func_00930F30(void* arg) {
    T18Params930F30 p;
    func_00265B20(&p, 0x80, 0x20000009, arg);
    p.w[12] = 0x3F800000;
    p.f13 = 0.1f;
    p.w14[2] = 0x0;
    p.w14[3] = 0x1;
    p.w14[4] = 0x1;
    p.w14[5] = 0x0;
    p.w14[6] = 0x1;
    p.w14[7] = 0x0;
    p.w14[8] = 0x41A00000;
    p.w14[9] = 0x43B40000;
    p.w14[10] = 0x40400000;
    p.w14[11] = 0x3F800000;
    p.w14[12] = 0x0;
    p.w14[13] = 0x40A00000;
    p.w14[14] = 0x40E00000;
    p.w14[15] = 0x40A00000;
    p.w14[16] = 0x41200000;
    p.w14[17] = 0x40400000;
    return new CC_00931040(p);
}
