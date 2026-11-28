/* w17: ENM_NIGH 0x00930140, 184 bytes. Parameter-block factory: stack block initialised by func_00265B20, filled, then new + out-of-line constructor; store order is the observed one; roles TENTATIVE. */
#include "common.h"
extern "C" void func_00265B20(void* self, s32 size, u32 flags, void* arg);
struct W17Params { u32 w[0x26]; };
struct CC_00930250 { u8 raw[0x1000]; CC_00930250(const W17Params& p); };
extern "C" CC_00930250* func_00930140(void* arg) {
    W17Params p;
    func_00265B20(&p, 0x98, 0x2000001D, arg);
    p.w[11] = 0x0;
    p.w[12] = 0x3F800000;
    p.w[13] = 0x40400000;
    p.w[14] = 0x40A00000;
    p.w[15] = 0x3F800000;
    p.w[16] = 0x3F800000;
    p.w[17] = 0x1;
    p.w[18] = 0x0;
    p.w[20] = 0x41200000;
    p.w[21] = 0x0;
    p.w[22] = 0x3;
    p.w[23] = 0x41A00000;
    p.w[25] = 0x0;
    p.w[29] = 0x40400000;
    p.w[30] = 0x40800000;
    p.w[31] = 0x1;
    p.w[32] = 0x1;
    p.w[33] = 0x1;
    p.w[34] = 0x3;
    p.w[37] = 0x0;
    return new CC_00930250(p);
}
