#include "common.h"
extern "C" void func_000D6700(void*);
extern "C" void* func_000D6550(void*, int, int, int);
struct S { char pad[0x50]; u32 n; void** arr; };
extern "C" void* func_000E1120(S* s, u32 i, void* a) {
    if (i < s->n) {
        if (s->arr[i]) {
            func_000D6700(s->arr[i]);
            s->arr[i] = 0;
        }
        s->arr[i] = func_000D6550(a, 0, 0, 0);
        return s->arr[i];
    }
    return 0;
}
