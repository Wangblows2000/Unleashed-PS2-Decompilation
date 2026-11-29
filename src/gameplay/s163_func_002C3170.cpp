#include "common.h"
struct E20 { int r; void* q; char pad[12]; };
struct S { char pad[0x14]; E20 e[1]; };
extern "C" int func_006AB9A8(void*);
extern "C" void func_002C3170(S* p, int i) {
    p->e[i].r = func_006AB9A8(p->e[i].q);
}
