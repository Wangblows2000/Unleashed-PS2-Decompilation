#include "common.h"
extern "C" void func_002D01F0(char*, int, int);
inline bool test(char* s, u32 n) { return ((*(u32**)(s + 0x14))[n >> 5] & (1 << (n & 0x1F))) != 0; }
extern "C" char* func_002CFF70(char* s) {
    for (unsigned long i = 0; i < *(u32*)(s + 4); i++) {
        if (*(int*)(s + 0x10) == 0 || *(int*)(*(char**)(s + 8) + (int)i * 0x50) < 0 || !test(s, *(u32*)(*(char**)(s + 8) + (int)i * 0x50))) {
            func_002D01F0(*(char**)(s + 8) + (int)i * 0x50 + 4, 0, 0);
        }
    }
    *(int*)(s + 0x1C) = 0;
    *(u8*)(s + 0x24) = 0;
    if (*(int*)(s + 0x10)) {
        while (*(int*)(s + 0x1C) < *(int*)(s + 0x20) && test(s, *(u32*)(s + 0x1C))) (*(int*)(s + 0x1C))++;
    }
    return s;
}
