#include "common.h"
extern "C" void func_0023AF90(char*, int, int);
extern "C" void func_004905A0(char* self) {
    for (u32 i = 0; i < *(u32*)(self + 0x14); i++) {
        char* o = *(char**)(*(char**)(self + 0x10) + i * 4);
        if (*(f32*)(o + 0x280) > 0.0f) {
            func_0023AF90(o, *(int*)(o + 0x260), 0);
            *(int*)(o + 0x280) = 0;
        }
    }
}
