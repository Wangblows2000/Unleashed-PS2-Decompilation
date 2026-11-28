#include "common.h"
struct E { char pad[4]; int v; char pad2[8]; int ch[2]; char pad3[4]; int h; char pad4[4]; };
struct S { char pad[0xC]; E e[1]; };
extern "C" void func_006B2CD0(int h, int v);
extern "C" void func_006B2E70(int h, int c, int v);
extern "C" void func_0031D2E0(S* s, int i, int c) {
    if (c == 2) {
        func_006B2CD0(s->e[i].h, -0x3C0);
        s->e[i].v = -0x3C0;
    } else {
        func_006B2E70(s->e[i].h, c, -0x3C0);
        s->e[i].ch[c] = -0x3C0;
    }
}
