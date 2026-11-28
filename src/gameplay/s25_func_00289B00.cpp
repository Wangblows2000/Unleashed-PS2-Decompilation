#include "common.h"
struct S25F { char pad[8]; s32 v; };
extern "C" void func_00289BA0(void* o, s32 a, void* x, void* c, void* d, void* e, void* f, void* g, s32 fl, s32 z);
extern "C" void func_00289B00(S25F* o, S25F* x, void* c, void* d, void* e, void* f, void* g, s32 fl) {
    s32 v = x->v;
    if (v >= 0) {
        if (!(fl & 4) && !(fl & 2) && ((fl & 1) || o->v)) return;
        o->v = 1;
        func_00289BA0(o, v, x, c, d, e, f, g, fl, 0);
    }
}
