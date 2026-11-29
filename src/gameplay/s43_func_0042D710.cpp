#include "common.h"
struct Q { char pad[4]; unsigned short h; };
struct S { Q* p; short h4; char b6; char pad7; int i8; int iC; char pad10[0x2C]; int i3C; };
extern "C" void func_000FE1A0(void*, void*);
extern "C" void func_0042D210(void*, void*, int);
extern "C" void func_000FD0C0(void*, int);
extern "C" void func_0042D710(S* t) {
    if (t->p) {
        Q* q = t->p;
        if (q) { q->h |= 1; t->p = 0; }
        t->b6 = 0;
        t->i8 = 0;
        t->i8 = 0x65;
        t->iC = 0;
        char buf[0x30];
        func_000FE1A0(buf, (char*)t + 0x10);
        func_0042D210(t, buf, t->i3C);
        func_000FD0C0(buf, -1);
        t->i8 = 0;
        t->h4 = -1;
        t->b6 = 1;
    }
}
