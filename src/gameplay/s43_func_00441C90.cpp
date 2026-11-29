#include "common.h"
extern "C" void func_003D83D0(void*, f32);
extern "C" void func_00441D00(void*);
extern "C" void func_00441D80(void*);
extern "C" void func_00441C90(char* t, f32 dt) {
    f32 x = *(f32*)(t + 0x208) + dt / *(f32*)(t + 0x1A0);
    *(f32*)(t + 0x208) = x;
    if (!(x < 1.0f)) *(f32*)(t + 0x208) = 0;
    func_003D83D0(t + 0x1DC, *(f32*)(t + 0x208));
    func_00441D00(t);
    func_00441D80(t);
}
