#include "common.h"
class E { public: virtual void v0(); virtual void v1(); char pad[0x18]; };
struct S { char pad[0x1BC]; E e[3]; };
extern "C" void func_00508170(S* s) {
    for (int i = 0; i < 3; i++) s->e[i].v1();
}
