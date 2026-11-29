#include "common.h"
extern "C" void func_00265B20(void* self, s32 size, u32 flags, void* arg);
struct U07Params008DB570 { u32 w[25]; };
struct CC_008DB650 { u8 raw[0xAD0]; CC_008DB650(const U07Params008DB570& p); };
extern "C" CC_008DB650* func_008DB570(void* arg) {
    U07Params008DB570 p;
    func_00265B20(&p, 0x64, 0x2000000C, arg);
    p.w[12] = 0x3F800000;
    p.w[13] = 0x40000000;
    p.w[24] = 0x3F800000;
    p.w[16] = 0x42200000;
    p.w[17] = 0x41700000;
    p.w[18] = 0x41200000;
    p.w[19] = 0x41F00000;
    p.w[23] = 0x0;
    p.w[20] = 0x0;
    p.w[22] = 0x0;
    return new CC_008DB650(p);
}
