#include "common.h"
struct S { char pad[0x1A4]; s32 f1A4; char pad2[0x1F0 - 0x1A8]; char sub[0x29]; u8 b219; };
extern "C" int func_003D8530(void*);
extern "C" void func_004860D0(S* s) {
    if (func_003D8530(s->sub) == 0) {
        if (s->f1A4 != 0) s->b219 = 0;
        else s->b219++;
    }
}
