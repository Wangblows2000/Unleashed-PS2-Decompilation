#include "common.h"
extern "C" void func_0051CAF0(s32, s32, s32*);
extern "C" s32 func_00533170(s32* p) {
    s32 r = 0;
    s32 b = p[9]; s32 a = p[7];
    if ((p[1] & 0xE77) != 4) return *(volatile s32*)&r;
    func_0051CAF0(b, a, &r);
    return r;
}
