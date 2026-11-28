#include "common.h"
struct S { char pad[0xAC]; char* base; int idx; };
extern "C" char D_007F5810[];
extern "C" char D_007F5830[];
extern "C" int func_00681890(char*, char*);
extern "C" char* func_003F4E70(S* s) {
    if (func_00681890(s->base + s->idx * 0xC0 + 0x40, D_007F5810) == 0) return D_007F5830;
    return s->base + s->idx * 0xC0 + 0x40;
}
