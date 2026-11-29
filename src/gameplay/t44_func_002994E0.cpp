#include "common.h"
extern "C" void func_001FA490(void*, void*);
extern "C" void func_00297BE0(void*, int);
extern "C" u8 D_007C2DE0[];
extern "C" void func_002994E0(char* s, u8 v) {
    if (*(u8*)(s + 0x22C) != v) {
        if (v == 0) {
            func_001FA490(s + 0x310, D_007C2DE0);
            *(int*)(s + 0x350) = 0;
            *(int*)(s + 0x354) = 0;
        }
        *(u8*)(s + 0x22C) = v;
        *(u8*)(s + 0x1C0) = 0;
        func_00297BE0(s, 0);
    }
}
