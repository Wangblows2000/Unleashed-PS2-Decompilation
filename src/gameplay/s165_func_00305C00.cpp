#include "common.h"
extern "C" void func_000D6BF0(void*);
struct T00305C00 { void* b; };
extern "C" s32 func_00305C00(void* v) {
    if (v) {
        T00305C00* t = (T00305C00*)v;
        if (t) {
            func_000D6BF0(t->b);
            func_000D6BF0(t);
        }
    }
    return 0;
}
