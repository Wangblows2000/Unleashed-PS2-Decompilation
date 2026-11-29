#include "common.h"
extern "C" int func_00442060();
extern "C" char* func_001F7D20(int);
extern "C" char* func_000FDA10(char*, int);
extern "C" void func_003D7B70(char*, int, int);
extern "C" void func_000DA540(char*, char*, char*);
extern "C" void func_003D7F10(char*, char*, int);
extern "C" void func_003D8080(char*, int, int);
extern "C" void func_003D82B0(char*, int);
extern "C" void func_003D83D0(char*, f32);
extern "C" void func_004418D0(char* self) {
    char* x = func_001F7D20(func_00442060());
    func_003D7B70(self + 0x1A4, *(int*)(func_000FDA10(func_000FDA10(x, 0), 0) + 0x14), 1);
    func_000DA540(self + 0x1C4, self + 0x1A4, func_000FDA10(x, 1));
    func_003D7F10(self + 0x1DC, self + 0x1A4, 1);
    func_003D8080(self + 0x1DC, 0, *(int*)(func_000FDA10(func_000FDA10(x, 2), 0) + 0x14));
    func_003D82B0(self + 0x1DC, 0);
    func_003D83D0(self + 0x1DC, 0.0f);
}
