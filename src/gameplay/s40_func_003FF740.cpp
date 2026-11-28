#include "common.h"
extern "C" void func_00400060(void*);
extern "C" void func_00400180(void*, int);
extern "C" void func_003D82B0(void*, int);
extern "C" void func_003D83D0(void*, f32);
extern "C" void func_003D84C0(void*, f32);
extern "C" void func_003FF740(char* s) {
    func_00400060(s);
    if (*(int*)(s + 0x1B4) == 1) func_00400180(s, 3);
    else func_00400180(s, 2);
    func_003D82B0(s + 0x1F0, 1);
    func_003D83D0(s + 0x1F0, 0.0f);
    func_003D84C0(s + 0x1F0, 1.0f);
    ((u8*)s)[0x229] = ((u8*)s)[0x229] + 1;
}
