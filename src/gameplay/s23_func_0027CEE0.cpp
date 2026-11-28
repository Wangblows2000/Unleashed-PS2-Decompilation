#include "common.h"
extern "C" void func_0027CF50(char*, char*);
extern "C" void func_0027CEE0(char* self, char* x, char* y) {
    if (!*(int*)(x + 0x58)) *(int*)(self + 0x8C) = 0;
    else *(int*)(self + 0x8C) = 1;
    if (!y) func_0027CF50(self, x + 0x5C);
    else func_0027CF50(self, y);
    *(u8*)(self + 0x80) = 1;
}
