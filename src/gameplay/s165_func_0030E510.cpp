#include "common.h"
extern "C" void func_000D6BF0(void*);
struct T0030E510 { void* b; };
extern "C" s32 func_0030E510(void* v) {
    if (v) {
        T0030E510* t = (T0030E510*)v;
        if (t) {
            func_000D6BF0(t->b);
            func_000D6BF0(t);
        }
    }
    return 0;
}
