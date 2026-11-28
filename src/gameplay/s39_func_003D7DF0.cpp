#include "common.h"
struct O7 { int p0; int f4; int p8; void* fC; int f10; int f14; int f18; };
extern "C" int func_00527A60(void*);
extern "C" void func_00527A30(int, int, int, int, int);
extern "C" int func_003D7DF0(O7* s, int a1, int a2, int a3) {
    int r = func_00527A60(s->fC);
    if (s->f18) {
        func_00527A30(a2, s->f4, r, s->f18, a3);
        return 1;
    }
    return 0;
}
