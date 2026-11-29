#include "common.h"
extern "C" char D_007F6D80[];
extern "C" char* func_001F7D20(int);
extern "C" char* func_000FDA10(char*, int);
extern "C" void func_003D7B70(void*, int, int);
extern "C" void func_000DA540(void*, void*, char*);
extern "C" void func_003D7F10(void*, void*, int);
extern "C" void func_003D8080(void*, int, int);
extern "C" void func_003D82B0(void*, int);
extern "C" void func_00409B10(char* self) {
    int idx = *(int*)(self + 0x19C);
    char* x = func_001F7D20(*(int*)(D_007F6D80 + idx * 20));
    char* z = func_000FDA10(func_000FDA10(x, 0), 0);
    func_003D7B70(self + 0x1AC, *(int*)(z + 0x14), 1);
    func_000DA540(self + 0x1CC, self + 0x1AC, func_000FDA10(x, 1));
    func_003D7F10(self + 0x1E4, self + 0x1AC, 1);
    char* r = func_000FDA10(func_000FDA10(x, 2), 0);
    func_003D8080(self + 0x1E4, 0, *(int*)(r + 0x14));
    func_003D82B0(self + 0x1E4, 0);
}
