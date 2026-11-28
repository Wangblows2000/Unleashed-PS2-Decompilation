#include "common.h"
class B { public: char pad[0x110]; virtual void v0(); virtual void v1(int); };
class E : public B { public: char pad2[0x300-0x114]; };
struct S { E e[4]; char pad[0xD05 - 0xC00]; char c05, c06; };
extern "C" void func_000E1BB0(void*, int);
extern "C" void func_000E1750(S* s) {
    for (int i = 0; i < 4; i++) {
        s->e[i].v1(i);
        func_000E1BB0(s, i);
    }
    s->c06 = 1;
    s->c05 = 0;
}
