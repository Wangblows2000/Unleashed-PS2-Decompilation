#include "common.h"
struct E { u8 f0; char p[0x2F]; };
struct S { char p[0x60]; E* f60; char p64[8]; u8 f6C; char p6D[7]; char f74[4]; };
extern "C" s32 func_003BC8D0(void* q);
extern "C" s32 func_003BC710(void* q);
extern "C" void func_003BB6E0(S* s) {
    s->f6C = 0;
    if (func_003BC8D0(s->f74)) {
        s->f60[func_003BC710(s->f74) - 1].f0 = 1;
    }
}
