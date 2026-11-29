#include "common.h"
struct N { char pad[0x14]; int f14; };
extern "C" int D_007F5710[];
extern "C" int func_001F7D20(int);
extern "C" N* func_000FDA10(int, int);
extern "C" void func_003D7B70(void*, int, int);
extern "C" void func_000DA540(void*, void*, N*);
extern "C" void func_003D7F10(void*, void*, int);
extern "C" void func_003D8080(void*, int, int);
extern "C" void func_003D82B0(void*, int);
extern "C" void func_003F1880(char* self) {
    int s1 = func_001F7D20(D_007F5710[*(int*)(self + 0x19C) * 5]);
    func_003D7B70(self + 0x1A8, func_000FDA10((int)func_000FDA10(s1, 0), 0)->f14, 1);
    func_000DA540(self + 0x1E8, self + 0x1A8, func_000FDA10(s1, 1));
    func_003D7F10(self + 0x218, self + 0x1A8, 1);
    func_003D8080(self + 0x218, 0, func_000FDA10((int)func_000FDA10(s1, 2), 0)->f14);
    func_003D82B0(self + 0x218, 0);
    func_003D7B70(self + 0x1C8, func_000FDA10((int)func_000FDA10(s1, 0), 1)->f14, 0);
    func_000DA540(self + 0x200, self + 0x1C8, func_000FDA10(s1, 1));
}
