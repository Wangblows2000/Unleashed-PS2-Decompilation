#include "common.h"
extern "C" void func_000D6700(void* p);
struct S42B { char pad[4]; s32 f4, f8, fC; void* f10; void* f14; void* f18; void* f1C; };
extern "C" void func_003D7C40(S42B* t) {
    if (t->f1C) { func_000D6700(t->f1C); t->f1C = 0; }
    if (t->f18) { func_000D6700(t->f18); t->f18 = 0; }
    if (t->f14) { func_000D6700(t->f14); t->f14 = 0; }
    if (t->f10) { func_000D6700(t->f10); t->f10 = 0; }
    t->fC = 0; t->f8 = 0; t->f4 = 0;
}
