#include "common.h"
extern "C" void func_003D83D0(void*, f32);
extern "C" void func_00431640(void*);
extern "C" void func_004311F0(char* t, f32 dt) {
    f32 lim = (90.0f - *(f32*)(t + 0x1A4)) / 90.0f;
    f32 x = *(f32*)(t + 0x230) + dt;
    *(f32*)(t + 0x230) = x;
    if (!(x < lim)) {
        *(f32*)(t + 0x230) = lim;
        ((unsigned char*)t)[0x22D] += 1;
    }
    func_003D83D0(t + 0x204, *(f32*)(t + 0x230));
    func_00431640(t);
}
