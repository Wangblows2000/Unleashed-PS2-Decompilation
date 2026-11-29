#include "common.h"
struct E { char b[0x50]; };
struct Src { s32 n; E* e; };
struct Arr { char pad[4]; E* e; };
struct S { char pad[0x10]; void* mem; Arr* arr; };
extern "C" s32 func_0051ED40(s32 n);
extern "C" void* func_000D6550(s32 n, s32 a, s32 b, s32 c);
extern "C" void func_0051ED60(void* p, s32 n, void* m);
extern "C" void func_0067EB10(void* d, const void* s, u32 n);
extern "C" void func_00509F70(S* s, Src* src) {
    s32 n = src->n;
    void* m = func_000D6550(func_0051ED40(n), 0, 0, 0);
    s->mem = m;
    func_0051ED60(&s->arr, n, m);
    for (s32 i = 0; i < n; i++) {
        func_0067EB10(&s->arr->e[i], &src->e[i], 0x50);
    }
}
