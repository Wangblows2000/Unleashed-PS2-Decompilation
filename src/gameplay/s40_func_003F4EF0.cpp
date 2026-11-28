#include "common.h"
struct S { char pad[0xAC]; char* base; int idx; };
extern "C" char D_007F5810[];
extern "C" char D_007F5890[];
extern "C" int func_00681890(char*, char*);
extern "C" int func_00682150(char*, char*);
extern "C" int func_003F4EF0(S* s) {
    if (func_00681890(s->base + s->idx * 0xC0 + 0x60, D_007F5810) == 0) return 0;
    return func_00682150(s->base + s->idx * 0xC0 + 0x60, D_007F5890) == 0;
}
