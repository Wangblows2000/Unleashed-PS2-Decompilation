#include "common.h"
struct E00343B60 { s32 a; s32 b; };
struct V00343B60 { E00343B60* d; };
struct S00343B60 { char pad[0x48]; V00343B60 v; };
extern "C" s32 func_00343B60(S00343B60* s, s32 i) {
    E00343B60* q;
    V00343B60* v;
    E00343B60* p;
    v = &s->v;
    p = v->d + i;
    q = p;
    return q->a;
}
