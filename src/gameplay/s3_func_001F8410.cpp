#include "common.h"
struct O { char p[0x50]; int v; };
struct S { char p[0xB8]; O* o; };
extern "C" int D_0087F7B0[4];
extern "C" int func_0010CE10(int, int);
extern "C" int func_001F8410(S* s) {
    if (s->o) return func_0010CE10(D_0087F7B0[0], s->o->v);
    return 0;
}
