#include "common.h"
extern "C" void func_00265B20(void* self, s32 size, u32 flags, void* arg);
struct T05Params8E16C0 { u32 w[36]; };
struct CC_008E17D0 { u8 raw[0xB30]; CC_008E17D0(const T05Params8E16C0& p); };
extern "C" CC_008E17D0* func_008E16C0(void* arg) {
    T05Params8E16C0 p;
    func_00265B20(&p, 0x90, 0x20000001, arg);
    p.w[12] = 0x3F800000;
    p.w[20] = 0x3F800000;
    p.w[21] = 0x41200000;
    p.w[22] = 0x43B40000;
    p.w[23] = 0x41F00000;
    p.w[11] = 0x0;
    p.w[13] = 0x0;
    p.w[16] = 0x0;
    p.w[17] = 0x0;
    p.w[18] = 0x0;
    p.w[19] = 0x0;
    p.w[24] = 0x0;
    p.w[25] = 0x0;
    p.w[26] = 0x0;
    p.w[27] = 0x0;
    p.w[28] = 0x0;
    p.w[29] = 0x0;
    p.w[35] = 0x0;
    p.w[30] = 0x0;
    p.w[31] = 0x0;
    p.w[32] = 0x0;
    p.w[33] = 0x0;
    p.w[34] = 0x0;
    return new CC_008E17D0(p);
}
