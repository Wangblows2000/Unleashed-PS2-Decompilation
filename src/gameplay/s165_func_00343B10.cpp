#include "common.h"
struct E00343B10 { s32 a; s32 b; };
struct V00343B10 { E00343B10* d; };
struct S00343B10 { char pad[0x54]; V00343B10 v; };
extern "C" s32 func_00343B10(S00343B10* s, s32 i) {
    E00343B10* q;
    V00343B10* v;
    E00343B10* p;
    v = &s->v;
    p = v->d + i;
    q = p;
    return q->a;
}
