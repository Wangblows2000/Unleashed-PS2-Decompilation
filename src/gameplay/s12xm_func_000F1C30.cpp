#include "common.h"
extern "C" void func_000FD0C0(void* p, s32 f);
extern "C" void func_000D2760(void* p, s32 f);
extern "C" void func_000D6BF0(void* p);
extern "C" void* func_000F1C30(char* p, s16 f) {
    if (p != 0) {
        func_000FD0C0(p + 0xC, -1);
        func_000D2760(p, -1);
        if (f > 0) {
            func_000D6BF0(p);
        }
    }
    return p;
}
