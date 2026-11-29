#include "common.h"
extern "C" void func_000D6BF0(void*);
struct T003159E0 { void* b; };
extern "C" s32 func_003159E0(void* v) {
    if (v) {
        T003159E0* t = (T003159E0*)v;
        if (t) {
            func_000D6BF0(t->b);
            func_000D6BF0(t);
        }
    }
    return 0;
}
