#include "common.h"
extern "C" void func_000D6700(void*);
extern "C" void func_000D6C10(void*);
struct S { char pad[0x50]; u32 n; void** arr; int f58; };
extern "C" void func_000E11C0(S* s) {
    for (u32 i = 0; i < s->n; i++) {
        if (s->arr[i]) {
            func_000D6700(s->arr[i]);
            s->arr[i] = 0;
        }
    }
    if (s->arr) {
        func_000D6C10(s->arr);
        s->arr = 0;
    }
    s->n = 0;
    s->f58 = 0;
}
