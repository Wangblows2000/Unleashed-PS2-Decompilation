#include "common.h"
extern "C" void func_000D6BF0(void*);
struct T00312DC0 { void* b; };
extern "C" s32 func_00312DC0(void* v) {
    if (v) {
        T00312DC0* t = (T00312DC0*)v;
        if (t) {
            func_000D6BF0(t->b);
            func_000D6BF0(t);
        }
    }
    return 0;
}
