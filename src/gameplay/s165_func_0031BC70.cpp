#include "common.h"
extern "C" void func_000D6BF0(void*);
struct T0031BC70 { void* b; };
extern "C" s32 func_0031BC70(void* v) {
    if (v) {
        T0031BC70* t = (T0031BC70*)v;
        if (t) {
            func_000D6BF0(t->b);
            func_000D6BF0(t);
        }
    }
    return 0;
}
