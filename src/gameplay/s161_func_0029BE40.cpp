#include "common.h"
extern "C" s32 func_0029C080(void* p, s32 a, s32 b, s32 c);
struct S29BE40 { char pad[4]; s32 a; s32 b; s32 c; char d[1]; };
extern "C" void func_0029BE40(S29BE40* s, s32 x) {
    if (s->c) s->a = func_0029C080(s->d, s->a, x, s->b);
}
