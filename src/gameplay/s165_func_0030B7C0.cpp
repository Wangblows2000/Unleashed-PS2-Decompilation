#include "common.h"
extern "C" void func_000D6BF0(void*);
struct T0030B7C0 { void* b; };
extern "C" s32 func_0030B7C0(void* v) {
    if (v) {
        T0030B7C0* t = (T0030B7C0*)v;
        if (t) {
            func_000D6BF0(t->b);
            func_000D6BF0(t);
        }
    }
    return 0;
}
