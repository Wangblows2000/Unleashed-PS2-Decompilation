#include "common.h"
extern "C" void func_006B0F48(void*);
struct E0031CBA0 { void* p; char pad[0x20]; };
struct S0031CBA0 { char pad[0x28]; E0031CBA0 e[1]; };
extern "C" void func_0031CBA0(S0031CBA0* self, s32 i) {
    void* p = self->e[i].p;
    if (p) func_006B0F48(p);
}
