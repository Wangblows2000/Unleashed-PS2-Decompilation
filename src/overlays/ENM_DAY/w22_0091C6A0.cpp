/* w22: ENM_DAY 0x0091C6A0. Parameter-block factory: stack block initialised by func_00265B20, filled, then new + out-of-line constructor; store order is the observed one; roles TENTATIVE. */
#include "common.h"
extern "C" void func_00265B20(void* self, s32 size, u32 flags, void* arg);
struct W22Params { u32 w[20]; };
struct CC_0091C770 { u8 raw[0x17A0]; CC_0091C770(const W22Params& p); };
extern "C" CC_0091C770* func_0091C6A0(void* arg) {
    W22Params p;
    func_00265B20(&p, 0x50, 0x20000010, arg);
    p.w[12] = 0x41200000;
    p.w[13] = 0x40800000;
    p.w[16] = 0x3F800000;
    p.w[18] = 0x40A00000;
    p.w[19] = 0xC1A00000;
    p.w[17] = 0xFFFFFFFF;
    return new CC_0091C770(p);
}

