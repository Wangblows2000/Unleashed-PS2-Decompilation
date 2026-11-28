/* w17: ENM_NIGH 0x008FA450, 192 bytes. Parameter-block factory: stack block initialised by func_00265B20, filled, then new + out-of-line constructor; store order is the observed one; roles TENTATIVE. */
#include "common.h"
extern "C" void func_00265B20(void* self, s32 size, u32 flags, void* arg);
struct W17Params { u32 w[0x24]; };
struct CC_008FA560 { u8 raw[0xDB0]; CC_008FA560(const W17Params& p); };
extern "C" CC_008FA560* func_008FA450(void* arg) {
    W17Params p;
    func_00265B20(&p, 0x90, 0x20000017, arg);
    p.w[11] = 0x0;
    p.w[12] = 0x3F800000;
    p.w[13] = 0x40A00000;
    p.w[14] = 0x40A00000;
    p.w[15] = 0x3F800000;
    p.w[16] = 0x3F800000;
    p.w[17] = 0x1;
    p.w[18] = 0x0;
    p.w[19] = 0x0;
    p.w[20] = 0x0;
    p.w[21] = 0x0;
    p.w[22] = 0x41200000;
    p.w[23] = 0x0;
    p.w[24] = 0x41A00000;
    p.w[25] = 0x40400000;
    p.w[26] = 0x40A00000;
    p.w[27] = 0x1;
    p.w[28] = 0x1;
    p.w[29] = 0x40400000;
    p.w[31] = 0x0;
    p.w[32] = 0x0;
    p.w[30] = 0x0;
    p.w[34] = 0x0;
    p.w[35] = 0x0;
    return new CC_008FA560(p);
}
