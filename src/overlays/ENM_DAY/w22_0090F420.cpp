/* w22: ENM_DAY 0x0090F420. Parameter-block factory: stack block initialised by func_00265B20, filled, then new + out-of-line constructor; store order is the observed one; roles TENTATIVE. */
#include "common.h"
extern "C" void func_00265B20(void* self, s32 size, u32 flags, void* arg);
struct W22Params { u32 w[19]; };
struct CC_0090F4E0 { u8 raw[0xD50]; CC_0090F4E0(const W22Params& p); };
extern "C" CC_0090F4E0* func_0090F420(void* arg) {
    W22Params p;
    func_00265B20(&p, 0x4C, 0x2000000F, arg);
    p.w[12] = 0x40A00000;
    p.w[13] = 0x41000000;
    p.w[17] = 0x40800000;
    p.w[18] = 0xC1200000;
    p.w[16] = 0xFFFFFFFF;
    return new CC_0090F4E0(p);
}

