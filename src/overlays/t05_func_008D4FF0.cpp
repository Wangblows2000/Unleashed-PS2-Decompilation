#include "common.h"
extern "C" void func_00265B20(void* self, s32 size, u32 flags, void* arg);
extern "C" void* func_0067ECC8(void* d, s32 c, u32 n);
struct T05Params008D4FF0 { u32 w[31]; };
struct CC_008D5DF0 { u8 raw[0xB20]; CC_008D5DF0(const T05Params008D4FF0& p); };
extern "C" CC_008D5DF0* func_008D4FF0(void* arg) {
    T05Params008D4FF0 p;
    func_0067ECC8(&p, 0, 0x7C);
    func_00265B20(&p, 0x7C, 0x2000000D, arg);
    p.w[12] = 0x3F800000;
    p.w[13] = 0x3F800000;
    p.w[14] = 0x3F800000;
    p.w[15] = 0x3F800000;
    p.w[16] = 0x3F800000;
    p.w[17] = 0x3F800000;
    p.w[18] = 0x3F800000;
    p.w[19] = 0x3F800000;
    p.w[20] = 0x43B40000;
    p.w[21] = 0x40000000;
    p.w[22] = 0x1;
    p.w[23] = 0x3F800000;
    p.w[24] = 0x3F800000;
    p.w[25] = 0x0;
    p.w[29] = 0x0;
    p.w[30] = 0x0;
    return new CC_008D5DF0(p);
}
