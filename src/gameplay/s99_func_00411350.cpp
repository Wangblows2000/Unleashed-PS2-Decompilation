#include "common.h"
extern "C" int func_00412600(void*);
extern "C" char* func_001F7D20(int);
extern "C" char* func_000FDA10(char*, int);
extern "C" void func_003D7B70(void*, int, int);
extern "C" void func_000DA540(void*, void*, char*);
extern "C" void func_003D7F10(void*, void*, int);
extern "C" void func_003D8080(void*, int, int);
extern "C" void func_00411350(char* self) {
    char* x = func_001F7D20(func_00412600(self));
    char* z = func_000FDA10(func_000FDA10(x, 0), 0);
    func_003D7B70(self + 0x1B8, *(int*)(z + 0x14), 1);
    func_000DA540(self + 0x1D8, self + 0x1B8, func_000FDA10(x, 1));
    func_003D7F10(self + 0x1F0, self + 0x1B8, 1);
    char* r = func_000FDA10(func_000FDA10(x, 2), 0);
    func_003D8080(self + 0x1F0, 0, *(int*)(r + 0x14));
}
