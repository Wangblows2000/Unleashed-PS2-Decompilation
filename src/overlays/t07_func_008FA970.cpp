#include "common.h"
extern "C" void func_00265B20(void* self, s32 size, u32 flags, void* arg);
struct T07Params8FA970 { u32 w[42]; };
struct CC_008FAA90 { u8 raw[0xCA0]; CC_008FAA90(const T07Params8FA970& p); };
extern "C" CC_008FAA90* func_008FA970(void* arg) {
    T07Params8FA970 p;
    func_00265B20(&p, 0xA8, 0x20000006, arg);
    p.w[12] = 0x3F800000;
    p.w[13] = 0x0;
    p.w[16] = 0x0;
    p.w[17] = 0x0;
    p.w[18] = 0x0;
    p.w[19] = 0x41A00000;
    p.w[21] = 0x41F00000;
    p.w[20] = 0x43B40000;
    p.w[22] = 0x3F800000;
    p.w[23] = 0x0;
    p.w[24] = 0x0;
    p.w[25] = 0x3F800000;
    p.w[26] = 0x40E00000;
    p.w[27] = 0x40A00000;
    p.w[28] = 0x41700000;
    p.w[29] = 0x40E00000;
    p.w[30] = 0x43700000;
    p.w[31] = 0x3FC00000;
    p.w[32] = 0x42B40000;
    p.w[33] = 0x40400000;
    return new CC_008FAA90(p);
}
