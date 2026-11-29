#include "common.h"
extern "C" char D_007FC9D0[];
extern "C" char D_007FC9E0[];
extern "C" char D_007FCA00[];
extern "C" char D_007FCA20[];
extern "C" char D_007FCA30[];
extern "C" int func_0046DA20(void* p);
extern "C" void func_00217920(void* d, void* s);
extern "C" void func_00467480(char* self) {
    if (!(u8)func_0046DA20(self)) {
        func_00217920(self + 0x430, D_007FC9D0);
        if (*(int*)(self + 0xBF0) == 2) {
            func_00217920(self + 0x430, D_007FC9E0);
            func_00217920(self + 0x430, D_007FCA00);
        }
    } else {
        func_00217920(self + 0x430, D_007FCA20);
        if (*(int*)(self + 0xBF0) == 2) func_00217920(self + 0x430, D_007FCA30);
    }
}
