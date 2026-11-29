#include "common.h"
extern "C" int func_0034C7B0(void* a);
struct E { char pad[0x48]; void* k; char pad2[4]; };
struct Obj { char pad[0xB8]; u32 count; E* arr; };
extern "C" int func_00346560(Obj* self, void* a1) {
    int sum;
    u32 i;
    E** pp1;
    E* e1;
    E** pp2;
    E* e2;
    u32 n;
    sum = 0;
    i = 0;
    goto test;
body:
    pp1 = &self->arr;
    e1 = *pp1 + i;
    if (a1 == e1->k) {
        pp2 = &self->arr;
        e2 = *pp2 + i;
        sum += func_0034C7B0(e2);
    }
    i++;
test:
    n = self->count;
    if (i < n) goto body;
    return sum;
}
