#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" void func_000D6BF0(void* a);
extern "C" void* func_0038DF60(char* t, s16 f) {
    if (t) {
        if (t + 0x10) {
            if (t + 0x10) {
                if (t + 0x20) *(void**)(t + 0x2C) = D_0084A2C0;
            }
            if (t + 0x10) {
                if (t + 0x40) *(void**)(t + 0x4C) = D_0084A2C0;
            }
        }
        if (f > 0) func_000D6BF0(t);
    }
    return t;
}
