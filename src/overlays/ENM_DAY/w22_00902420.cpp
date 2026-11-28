/* w22: ENM_DAY 0x00902420. Parameter-block factory: stack block initialised by func_00265B20, filled, then new + out-of-line constructor; store order is the observed one; roles TENTATIVE. */
#include "common.h"
extern "C" void func_00265B20(void* self, s32 size, u32 flags, void* arg);
struct W22Params { u32 w[42]; };
struct CC_00902540 { u8 raw[0xCA0]; CC_00902540(const W22Params& p); };
extern "C" CC_00902540* func_00902420(void* arg) {
    W22Params p;
    func_00265B20(&p, 0xA8, 0x20000007, arg);
    p.w[19] = 0x41A00000;
    p.w[12] = 0x3F800000;
    p.w[21] = 0x41F00000;
    p.w[22] = 0x3F800000;
    p.w[20] = 0x43B40000;
    p.w[25] = 0x3F800000;
    p.w[26] = 0x40E00000;
    p.w[35] = 0x3F800000;
    p.w[27] = 0x40A00000;
    p.w[36] = 0x3F800000;
    p.w[34] = 0x41200000;
    p.w[13] = 0x0;
    p.w[37] = 0x42340000;
    p.w[16] = 0x0;
    p.w[41] = 0x1;
    p.w[17] = 0x0;
    p.w[18] = 0x0;
    p.w[23] = 0x0;
    p.w[24] = 0x0;
    p.w[38] = 0x0;
    p.w[39] = 0x0;
    p.w[40] = 0x0;
    return new CC_00902540(p);
}
