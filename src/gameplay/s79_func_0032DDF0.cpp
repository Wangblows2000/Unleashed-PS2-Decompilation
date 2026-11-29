#include "common.h"
extern "C" void* func_001F7D20(s16);
extern "C" char* func_000FDA10(void*, int);
extern "C" void func_003D7B70(void*, int, int);
extern "C" void func_000DA540(void*, void*, void*);
extern "C" void func_003D85F0(void*, int);
extern "C" void func_003D8630(void*, void*);
extern "C" void func_003D8790(void*, int);
extern "C" void func_003D8750(void*);
extern "C" s16 D_007D4BF0[];
extern "C" void func_0032DDF0(char* s) {
    void* o = func_001F7D20(D_007D4BF0[*(int*)(s + 0x19C)]);
    func_003D7B70(s + 0x1B4, *(int*)(func_000FDA10(func_000FDA10(o, 0), 0) + 0x14), 1);
    func_000DA540(s + 0x1D4, s + 0x1B4, func_000FDA10(o, 1));
    func_003D85F0(s + 0x1EC, *(int*)(func_000FDA10(func_000FDA10(o, 2), 0) + 0x14));
    func_003D8630(s + 0x1EC, s + 0x1B4);
    func_003D8790(s + 0x1EC, 1);
    func_003D8750(s + 0x1EC);
}
