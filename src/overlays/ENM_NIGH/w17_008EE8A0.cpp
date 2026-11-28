/* w17: ENM_NIGH 0x008EE8A0, 160 bytes. Parameter-block factory: stack block initialised by func_00265B20, filled, then new + out-of-line constructor; store order is the observed one; roles TENTATIVE. */
#include "common.h"
extern "C" void func_00265B20(void* self, s32 size, u32 flags, void* arg);
struct W17Params { u32 w[0x1D]; };
struct CC_008EE990 { u8 raw[0xCF0]; CC_008EE990(const W17Params& p); };
extern "C" CC_008EE990* func_008EE8A0(void* arg) {
    W17Params p;
    func_00265B20(&p, 0x74, 0x20000014, arg);
    p.w[11] = 0x0;
    p.w[12] = 0x3F800000;
    p.w[13] = 0x40A00000;
    p.w[14] = 0x40A00000;
    p.w[15] = 0x3F800000;
    p.w[16] = 0x3F800000;
    p.w[18] = 0x0;
    p.w[21] = 0x41200000;
    p.w[22] = 0x3F800000;
    p.w[23] = 0x3F800000;
    p.w[24] = 0x0;
    p.w[19] = 0x0;
    p.w[25] = 0x41A00000;
    p.w[17] = 0x1;
    p.w[26] = 0x0;
    p.w[27] = 0x0;
    p.w[28] = 0x0;
    return new CC_008EE990(p);
}
