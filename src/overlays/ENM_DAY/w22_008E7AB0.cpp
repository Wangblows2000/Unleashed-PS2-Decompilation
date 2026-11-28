/* w22: ENM_DAY 0x008E7AB0. Parameter-block factory: stack block initialised by func_00265B20, filled, then new + out-of-line constructor; store order is the observed one; roles TENTATIVE. */
#include "common.h"
extern "C" void func_00265B20(void* self, s32 size, u32 flags, void* arg);
struct W22Params { u32 w[22]; };
struct CC_008E7B80 { u8 raw[0xA90]; CC_008E7B80(const W22Params& p); };
extern "C" CC_008E7B80* func_008E7AB0(void* arg) {
    W22Params p;
    func_00265B20(&p, 0x58, 0x20000003, arg);
    p.w[12] = 0x3F800000;
    p.w[21] = 0x3F800000;
    p.w[13] = 0x40A00000;
    p.w[17] = 0x41200000;
    p.w[18] = 0x40A00000;
    p.w[20] = 0x40400000;
    p.w[16] = 0x0;
    return new CC_008E7B80(p);
}

