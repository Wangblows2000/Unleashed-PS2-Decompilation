#include "common.h"
extern "C" int D_00765190[];
extern "C" void func_003D7DF0(void*, int, void*, void*);
extern "C" void* func_001090D0(void*, int);
extern "C" void func_002152F0(void*, void*);
extern "C" void func_00441D00(char* t) {
    char buf[0x40];
    for (int i = 0; i < 12; i++) {
        func_003D7DF0(t + 0x1A4, D_00765190[i], buf, t + 0xC0);
        func_002152F0(func_001090D0(t, i), buf);
    }
}
