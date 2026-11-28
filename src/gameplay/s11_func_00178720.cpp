#include "common.h"
struct T { s32 a; s32 n; void* p; };
extern "C" void func_000D6700(void* p);
extern "C" s32 func_00178940(T* t, s32 a);
extern "C" void* func_000D6550(s32 sz, s32 a, s32 b, s32 c);
extern "C" void func_00178720(T* t, s32 a) {
    if (t->p) {
        func_000D6700(t->p);
        t->p = 0;
    }
    t->a = a;
    t->n = func_00178940(t, a);
    t->p = func_000D6550(t->n << 2, 0, 0, 0);
}
