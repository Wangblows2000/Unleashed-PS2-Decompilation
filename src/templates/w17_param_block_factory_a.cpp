// Family template: parameter block factory: a 0x90-byte parameter block built on the stack (initialiser func_00265B20(
// &p, 0x90, 0x20000000|flags, arg)), filled with constants, then `return new CC_@A0@(p)` (operator new(@N2@),
// out-of-line constructor). Store order is the observed one; roles TENTATIVE. 168 bytes.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_00265B20(void* self, s32 size, u32 flags, void* arg);
struct W17Params { u32 w[0x24]; };
struct CC_@A0@ { u8 raw[@N2@]; CC_@A0@(const W17Params& p); };
extern "C" CC_@A0@* func_@SELF@(void* arg) {
    W17Params p;
    func_00265B20(&p, 0x90, 0x20000000 | @N1@, arg);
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
    p.w[31] = 0x0;
    p.w[32] = 0x0;
    p.w[30] = 0x0;
    p.w[34] = 0x0;
    p.w[35] = 0x0;
    return new CC_@A0@(p);
}
