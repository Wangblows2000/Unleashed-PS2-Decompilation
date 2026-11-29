#include "common.h"
struct E20 { void* q; char pad[16]; };
struct S { char pad[0x18]; E20 e[1]; };
extern "C" int func_006AD6E8(void*);
extern "C" bool func_002C2A80(S* p, int i) {
    void* q = p->e[i].q;
    if (!q) return 0;
    return func_006AD6E8(q) != 0;
}
