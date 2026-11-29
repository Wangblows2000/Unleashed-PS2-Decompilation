#include "common.h"
extern "C" char* func_000D6BD0(int);
extern "C" void func_000D6C60(void*, int);
extern "C" int func_000DF580(char* s) {
    if (*(char**)(s + 0xA00) == 0) {
        char* p;
        if ((p = func_000D6BD0(0x58)) != 0) {
            func_000D6C60(p, 0);
            *(int*)(p + 0x34) = 0;
            *(int*)(p + 0x38) = 0;
            *(int*)(p + 0x3C) = 0;
            *(int*)(p + 0x40) = 0;
            *(int*)(p + 0x44) = 0;
            *(int*)(p + 0x48) = 0;
            *(int*)(p + 0x4C) = 0;
            *(int*)(p + 0x50) = 0;
            *(int*)(p + 0x54) = 0;
            *(int*)(p + 0x28) = 5;
        }
        *(char**)(s + 0xA00) = p;
        return 1;
    }
    return 0;
}
