#include "common.h"
extern "C" void func_0034C9A0(void* a, void* b);
struct E { char pad[8]; u8 k; char pad2[0x47]; };
struct Obj { char pad[0xB8]; u32 count; E* arr; };
extern "C" void func_00349310(Obj* self) {
    u32 i;
    E** pp1;
    E* e1;
    E** pp2;
    E* e2;
    u32 n;
    i = 0;
    goto test;
body:
    pp1 = &self->arr;
    e1 = *pp1 + i;
    if (e1->k == 1) {
        pp2 = &self->arr;
        e2 = *pp2 + i;
        func_0034C9A0(e2, self);
    }
    i++;
test:
    n = self->count;
    if (i < n) goto body;
}
