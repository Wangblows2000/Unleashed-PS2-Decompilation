#include "common.h"
struct A { char pad[8]; s32 n; };
struct O { A* base; A* cur; char* lim; char p[0x10]; void* arr; };
extern "C" void func_000D6C10(void* p);
extern "C" void* func_000D6BE0(s32 n);
extern "C" void* func_00539830(void* p, void* f, s32 a, s32 sz, s32 n);
extern "C" void func_00363100();
static inline void d1(void* p) { func_000D6C10((char*)p - 0x10); }
static inline void d2(void* p) { if (p) d1(p); }
static inline void dd(void* p) { d2(p); }
extern "C" s32 func_00363030(O* o, A* a, s32 n) {
    if (o->arr) {
        dd(o->arr);
        o->arr = 0;
    }
    if (n > 0 && n < 0x20) {
        o->base = 0;
        return 0;
    }
    o->base = a;
    o->cur = a;
    o->lim = (char*)a + 0x20;
    s32 c = o->cur->n;
    if (c > 0) {
        void* p = func_000D6BE0(c * 8 + 0x10);
        o->arr = func_00539830(p, (void*)func_00363100, 0, 8, c);
    }
    return 1;
}
