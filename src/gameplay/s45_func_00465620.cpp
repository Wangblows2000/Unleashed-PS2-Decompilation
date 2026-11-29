#include "common.h"
struct E8 { void* a; int b; };
extern "C" E8 D_007FC5D0[];
extern "C" void* func_001F7D20(void* p);
extern "C" char* func_000FDA10(void* p, int n);
extern "C" void func_003D7B70(void* d, int a, int b);
extern "C" void func_000DA540(void* d, void* s, void* t);
extern "C" void func_00465620(char* s) {
    void* h = func_001F7D20(D_007FC5D0[*(int*)(s + 0x1A0)].a);
    char* v = func_000FDA10(func_000FDA10(h, 0), 0);
    func_003D7B70(s + 0x1A4, *(int*)(v + 0x14), 0);
    func_000DA540(s + 0x1C4, s + 0x1A4, func_000FDA10(h, 1));
}
