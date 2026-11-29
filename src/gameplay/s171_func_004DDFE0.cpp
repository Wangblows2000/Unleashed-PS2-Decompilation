#include "common.h"
struct S4DDFE0 { char pad[0x2C]; u32 fl; char pad2[0x60 - 0x30]; s32 v; char pad3[0xB0 - 0x64]; char sub[4]; };
struct T4DDFE0 { char pad[0x60]; s32 v; char pad3[0xB0 - 0x64]; char sub[4]; };
extern "C" void func_000D99E0(void*, s32, s32, u32, int, int);
extern "C" void func_004DDFE0(S4DDFE0* s, u32 a, int b) {
    if ((s->fl & 3) != 2) {
        func_000D99E0(s->sub, s->v, s->v, a, b, 1);
    } else {
        T4DDFE0* t = (T4DDFE0*)s;
        func_000D99E0(t->sub, t->v, t->v, a, b, 1);
    }
}
