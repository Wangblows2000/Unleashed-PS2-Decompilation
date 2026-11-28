#include "common.h"
struct E { char pad[4]; int v; char pad2[8]; int ch[2]; char pad3[4]; int h; char pad4[4]; };
struct S { char pad[0xC]; E e[1]; };
extern "C" void func_006B2CD0(int h, int v);
extern "C" void func_006B2E70(int h, int c, int v);
extern "C" void func_0031D250(S* s, int i, int v, int c) {
    if (v > 0) v = 0;
    else if (v < -0x3C0) v = -0x3C0;
    if (c == 2) {
        s->e[i].v = v;
        func_006B2CD0(s->e[i].h, v);
    } else {
        s->e[i].ch[c] = v;
        func_006B2E70(s->e[i].h, c, v);
    }
}
