#include "common.h"
extern "C" void func_000D6BF0(void*);
extern "C" s32 func_00436940(void* p, s32) {
    if (p) {
        register void* t = p;
        func_000D6BF0(t);
    }
    return 0;
}
