#include "common.h"
extern "C" s32* func_0042D140();
extern "C" s32* func_0042D080();
extern "C" s32* func_0042D0E0();
struct S249670 { char pad[0x560]; char* f560; char p[0x29AC]; s8 c[4]; };
extern "C" void func_00249670(S249670* s, s32 i) {
    char* p = s->f560 + (i << 2);
    s->c[0] = p[0x58C];
    s->c[1] = p[0x58D];
    s->c[2] = p[0x58E];
    s->c[3] = p[0x58F];
    s->c[0] = func_0042D140()[1];
    s->c[1] = func_0042D140()[0];
    s->c[2] = func_0042D080()[0];
    s->c[3] = func_0042D0E0()[3];
}
