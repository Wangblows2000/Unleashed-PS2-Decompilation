#include "common.h"
class B { public: char pad[0x110]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); };
class E : public B { public: char pad2[0x300-0x114]; };
struct S { E e[4]; };
extern "C" void func_000E17D0(S* s) { for (int i = 0; i < 4; i++) s->e[i].v3(); }
