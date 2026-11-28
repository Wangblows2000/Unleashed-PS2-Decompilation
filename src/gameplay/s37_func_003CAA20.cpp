#include "common.h"
extern "C" int func_001ED7D0(void* a, int b, int c);
extern "C" void* func_000DA3B0(void* a);
extern "C" void func_005256E0(void* a, void* b);
extern "C" void* D_00872F48;
extern "C" void func_003CAA20(char* self, void* b) {
    if (func_001ED7D0(D_00872F48, 0, 0) == 0) {
        func_005256E0(func_000DA3B0(self + 0xD58), b);
    } else {
        func_005256E0(func_000DA3B0(self + 0xD40), b);
    }
}
