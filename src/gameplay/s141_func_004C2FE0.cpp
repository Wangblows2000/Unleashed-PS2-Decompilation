#include "common.h"
extern "C" void* func_004C4040(void* self);
extern "C" char* func_001F7DA0(void* p);
extern "C" char* func_000FDA10(void* p, int i);
extern "C" void func_003D7B70(void* d, int a, int b);
extern "C" void func_000DA540(void* d, void* s, void* p);
extern "C" void func_003D85F0(void* d, int a);
extern "C" void func_003D8610(void* d, void* s);
extern "C" void func_003D8620(void* d, void* s);
extern "C" void func_003D8790(void* d, int a);
extern "C" void func_003D8750(void* d);
extern "C" void func_004C2FE0(char* self) {
    char* s2 = func_001F7DA0(func_004C4040(self));
    for (int i = 0; i < 3; i++) {
        int v0 = *(int*)(func_000FDA10(func_000FDA10(s2, 0), i) + 0x14);
        char* s0 = self + i * 32 + 0x1B0;
        func_003D7B70(s0, v0, 0);
        func_000DA540(self + i * 24 + 0x210, s0, func_000FDA10(s2, 1));
        int v4 = *(int*)(func_000FDA10(func_000FDA10(s2, 2), i) + 0x14);
        char* s4 = self + i * 16 + 0x258;
        func_003D85F0(s4, v4);
        func_003D8610(s4, s0);
        func_003D8620(s4, s0);
    }
    func_003D8790(self + 0x258, 1);
    func_003D8750(self + 0x258);
}
