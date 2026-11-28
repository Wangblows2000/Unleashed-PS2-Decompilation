#include "common.h"
extern "C" int func_0051F120(void* s);
extern "C" void func_005042D0(void* p);
struct S { char pad[0x30]; void* p30; char pad2[0x18]; unsigned fl; };
extern "C" int func_00504790(S* s) {
    int r = 1;
    if (s->fl & 1) r = func_0051F120(s);
    else if (s->fl & 0x8000) func_005042D0(s->p30);
    return r;
}
