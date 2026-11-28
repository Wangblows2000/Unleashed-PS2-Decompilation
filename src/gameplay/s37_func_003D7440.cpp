#include "common.h"
extern "C" char* D_0087354C;
extern "C" void func_000D9530(void* a);
extern "C" void func_000D9DD0(void* a, void* b, int c, int d);
extern "C" void func_003D7440(char* self) {
    int i = *(int*)(self + 0x19C);
    char* base = D_0087354C;
    char* p = base + i * 32 + 0x20;
    func_000D9530(base + i * 24 + 0x60);
    func_000D9DD0(self + 0xC0, p, 0x101, 0);
}
