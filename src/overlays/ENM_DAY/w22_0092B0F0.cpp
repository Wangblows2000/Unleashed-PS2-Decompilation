/* w22: ENM_DAY 0x0092B0F0. Parameter-block factory: stack block initialised by func_00265B20, filled, then new + out-of-line constructor; store order is the observed one; roles TENTATIVE. */
#include "common.h"
extern "C" void func_00265B20(void* self, s32 size, u32 flags, void* arg);
struct W22Params { u32 w[30]; };
struct CC_0092B1F0 { u8 raw[0xB60]; CC_0092B1F0(const W22Params& p); };
extern "C" CC_0092B1F0* func_0092B0F0(void* arg) {
    W22Params p;
    func_00265B20(&p, 0x78, 0x20000011, arg);
    p.w[17] = 0x3;
    p.w[12] = 0x3F800000;
    p.w[21] = 0x43B40000;
    p.w[13] = 0x0;
    p.w[19] = 0x41A00000;
    p.w[26] = 0x41700000;
    p.w[20] = 0x41F00000;
    p.w[23] = 0x3F800000;
    p.w[16] = 0x0;
    p.w[28] = 0x42700000;
    p.w[18] = 0x0;
    p.w[22] = 0x0;
    p.w[24] = 0x0;
    p.w[29] = 0x3F000000;
    p.w[25] = 0x41A00000;
    p.w[27] = 0x41F00000;
    return new CC_0092B1F0(p);
}
