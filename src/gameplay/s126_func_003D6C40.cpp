#include "common.h"
extern "C" void* func_001F7D20(int);
extern "C" void* func_000FDA10(void*, int);
extern "C" void func_003D7B70(void*, int, int);
extern "C" void func_000DA540(void*, void*, void*);
extern "C" void func_003D85F0(void*, int);
extern "C" void func_003D8630(void*, void*);
extern "C" void func_003D8790(void*, int);
extern "C" void func_003D8750(void*);
struct R { int a[6]; };
extern "C" R D_007F3500[];
extern "C" void func_003D6C40(char* t) {
    int i = 0;
    do {
        void* s = func_001F7D20(D_007F3500[i].a[0]);
        void* x = func_000FDA10(func_000FDA10(s, 0), 0);
        char* a = t + i * 32 + 0x20;
        func_003D7B70(a, *(int*)((char*)x + 0x14), 0);
        func_000DA540((char*)((int)t + ((i * 3) << 3)) + 0x60, a, func_000FDA10(s, 1));
        int q = *(int*)((char*)func_000FDA10(func_000FDA10(s, 2), 0) + 0x14);
        char* b = t + i * 16 + 0x90;
        func_003D85F0(b, q);
        func_003D8630(b, a);
        func_003D8790(b, 1);
        func_003D8750(b);
        i++;
    } while (i < 2);
}
