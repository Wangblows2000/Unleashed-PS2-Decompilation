/* w22: ENM_DAY 0x008E73A0. Parameter-block factory: stack block initialised by func_00265B20, filled, then new + out-of-line constructor; store order is the observed one; roles TENTATIVE. */
#include "common.h"
extern "C" void func_00265B20(void* self, s32 size, u32 flags, void* arg);
struct W22Params { u32 w[36]; };
struct CC_008E74B0 { u8 raw[0xB30]; CC_008E74B0(const W22Params& p); };
extern "C" CC_008E74B0* func_008E73A0(void* arg) {
    W22Params p;
    func_00265B20(&p, 0x90, 0x20000002, arg);
    p.w[13] = 0x40A00000;
    p.w[12] = 0x3F800000;
    p.w[21] = 0x41200000;
    p.w[20] = 0x3F800000;
    p.w[22] = 0x43B40000;
    p.w[34] = 0x3F800000;
    p.w[23] = 0x41F00000;
    p.w[11] = 0x0;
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
    return new CC_008E74B0(p);
}
