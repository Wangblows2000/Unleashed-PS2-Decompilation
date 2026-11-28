#include "common.h"
struct Flags { unsigned char f0 : 1; unsigned char f1 : 1; unsigned char f2 : 1; unsigned char f3 : 1; unsigned char f4 : 1; unsigned char f5 : 1; };
extern "C" Flags D_007A9300[];
struct O10DDD0 { int idx; int pad[2]; unsigned int which; };
extern "C" int func_0010DDD0(O10DDD0* o) {
    int r = 1;
    int idx = o->idx;
    switch (o->which) {
    case 0: r = D_007A9300[idx].f0; break;
    case 1: r = D_007A9300[idx].f1; break;
    case 2: r = D_007A9300[idx].f2; break;
    case 3: r = D_007A9300[idx].f3; break;
    case 4: r = D_007A9300[idx].f4; break;
    case 5: r = D_007A9300[idx].f5; break;
    }
    return r;
}
