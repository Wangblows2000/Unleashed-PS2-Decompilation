/* w22: ENM_DAY 0x008EB170. Parameter-block factory: stack block initialised by func_00265B20, filled, then new + out-of-line constructor; store order is the observed one; roles TENTATIVE. */
#include "common.h"
extern "C" void func_00265B20(void* self, s32 size, u32 flags, void* arg);
struct W22Params { u32 w[20]; };
struct CC_008EB240 { u8 raw[0xA70]; CC_008EB240(const W22Params& p); };
extern "C" CC_008EB240* func_008EB170(void* arg) {
    W22Params p;
    func_00265B20(&p, 0x50, 0x20000004, arg);
    p.w[12] = 0x3F800000;
    p.w[11] = 0x0;
    p.w[13] = 0x40A00000;
    p.w[16] = 0x0;
    p.w[17] = 0x42C80000;
    p.w[18] = 0x41A00000;
    p.w[19] = 0x43340000;
    return new CC_008EB240(p);
}

