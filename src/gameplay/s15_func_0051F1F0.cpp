#include "common.h"
extern "C" int func_00535730(void* s);
extern "C" int func_00534930(void* s);
struct S { char pad[0x4C]; unsigned fl; };
extern "C" int func_0051F1F0(S* s) {
    int n;
    if (s->fl & 0x4000) n = func_00535730(s);
    else n = func_00534930(s);
    return (n - 1) * 0x70 + 0xB0;
}
