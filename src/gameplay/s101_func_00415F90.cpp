#include "common.h"
extern "C" void* func_00416930(void*);
extern "C" void* func_001F7D20(void*);
extern "C" char* func_000FDA10(void*, int);
extern "C" void func_003D7B70(void*, int, int);
extern "C" void func_000DA540(void*, void*, void*);
extern "C" void func_00415F90(char* self) {
    void* s0 = func_001F7D20(func_00416930(self));
    func_003D7B70(self + 0x1B0, *(int*)(func_000FDA10(func_000FDA10(s0, 0), 0) + 0x14), 0);
    func_000DA540(self + 0x1F0, self + 0x1B0, func_000FDA10(s0, 1));
    func_003D7B70(self + 0x1D0, *(int*)(func_000FDA10(func_000FDA10(s0, 0), 1) + 0x14), 0);
    func_000DA540(self + 0x208, self + 0x1D0, func_000FDA10(s0, 1));
}
