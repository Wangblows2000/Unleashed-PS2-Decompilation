#include "common.h"
struct E { int f0; int v; char pad2[0x14]; int h; char pad4[4]; };
struct S { char pad[0xC]; E e[1]; };
extern "C" void func_006B2CD0(int h, int v);
extern "C" void func_006B1CF8(int h, int a, int b);
extern "C" void func_006B1B40(int h, int a);
extern "C" void func_006B13D0(int h, int a, int b);
extern "C" void func_0031CE30(S* s, int i, int c) {
    int h = s->e[i].h;
    func_006B2CD0(h, s->e[i].f0);
    func_006B1CF8(h, 1, 1);
    func_006B1B40(h, 1);
    func_006B13D0(h, 0, c);
    s->e[i].v = s->e[i].f0;
}
