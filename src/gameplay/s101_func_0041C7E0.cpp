#include "common.h"
struct T12 { int a, b, c; };
extern "C" T12 D_007F8260[];
extern "C" void* func_001F7D20(int);
extern "C" char* func_000FDA10(void*, int);
extern "C" void func_003D7B70(void*, int, int);
extern "C" void func_000DA540(void*, void*, void*);
extern "C" void func_0041C7E0(char* self) {
    for (int i = 0; i < 7; i++) {
        void* a = func_001F7D20(D_007F8260[i].a);
        int v = *(int*)(func_000FDA10(func_000FDA10(a, 0), 0) + 0x14);
        char* s2 = self + (i << 5) + 0x4C;
        func_003D7B70(s2, v, 0);
        func_000DA540(self + i * 24 + 0x12C, s2, func_000FDA10(a, 1));
    }
}
