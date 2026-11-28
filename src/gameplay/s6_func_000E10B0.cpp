#include "common.h"
extern "C" void func_000E11C0(void*);
extern "C" void* func_000D6BE0(u32);
struct S { char pad[0x50]; u32 n; void** arr; };
extern "C" void func_000E10B0(S* s, u32 n) {
    func_000E11C0(s);
    s->n = n;
    s->arr = (void**)func_000D6BE0(n * 4);
    for (u32 i = 0; i < s->n; i++) s->arr[i] = 0;
}
