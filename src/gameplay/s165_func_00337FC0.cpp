#include "common.h"
extern "C" void func_00335A80(void*);
extern "C" void func_00331570(void*);
extern "C" void func_00337FC0(char* self) {
    if (*(s32*)(self + 0x58)) {
        func_00335A80(self);
        s32* c = (s32*)(self + 0x80);
        if (*c >= 0) (*c)++;
    } else {
        func_00331570(self);
    }
}
