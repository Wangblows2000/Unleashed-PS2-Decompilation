#include "common.h"
extern "C" void* func_00168CE0();
extern "C" int func_00168D40(void*);
extern "C" void func_00161D50(void*, int);
extern "C" void func_000F67A0(void*, void*, void*, void*, f32);
extern "C" u8 D_007C2DD0[];
extern "C" int func_002AB330(char* p) {
    void* s0 = func_00168CE0();
    func_00161D50(p + 0x58, func_00168D40(p));
    if (*(int*)(p + 0x54) <= 0) return 0;
    func_000F67A0(s0, p + 0x40, D_007C2DD0, p + 0x40, 1.0f);
    return 1;
}
