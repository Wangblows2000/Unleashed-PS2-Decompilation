#include "common.h"
struct E20 { void* q; char pad[16]; };
struct S { char pad[0x18]; E20 e[1]; };
extern "C" void func_006AB8B8(void*);
extern "C" void func_006AD750(void*, int);
extern "C" void func_002C3000(S* p, int i) {
    void* q = p->e[i].q;
    func_006AB8B8(q);
    func_006AD750(q, 0);
}
