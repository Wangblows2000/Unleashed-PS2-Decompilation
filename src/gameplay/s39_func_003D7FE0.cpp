#include "common.h"
struct O7 { int p0; int f4; void* f8; void* fC; void* f10; u16 f14; };
extern "C" void func_000D6700(void*);
extern "C" void func_003D80A0(O7*, int);
extern "C" void func_003D7FE0(O7* s) {
    if (s->f10) { func_000D6700(s->f10); s->f10 = 0; }
    if (s->fC) { func_000D6700(s->fC); s->fC = 0; }
    s->f4 = 0;
    for (u32 i = 0; i < s->f14; i++) func_003D80A0(s, i);
    if (s->f8) { func_000D6700(s->f8); s->f8 = 0; }
    s->f14 = 0;
}
