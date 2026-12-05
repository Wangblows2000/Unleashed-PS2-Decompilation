#include "common.h"
extern "C" void func_000EA070(void* p, s32 f);
extern "C" void func_000D6BF0(void* p);
extern "C" void* func_000EA010(void* p, s16 f) {
    if (p != 0) {
        func_000EA070(p, -1);
        if (f > 0) {
            func_000D6BF0(p);
        }
    }
    return p;
}
