#include "common.h"
struct El { char pad[0x24]; u32 f24; };
struct Row { El e[7]; char pad[0x124 - 7 * 0x28]; };
struct S { char pad[0x18]; s32 f18; char pad2[4]; Row r[1]; };
extern "C" void* func_004F73E0(S*);
extern "C" s32 func_004F7930(void*);
extern "C" void func_004FE090(S*);
extern "C" void func_004FD8A0(S* s, s32* a) {
    Row* r = &s->r[func_004F7930(func_004F73E0(s))];
    El* e = &r->e[s->f18];
    if (*a) func_004FE090(s);
    else e->f24 |= 4;
}
