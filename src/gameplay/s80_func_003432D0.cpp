#include "common.h"
extern "C" void func_0034C230(void* a);
extern "C" void func_0034BD30(void* a);
extern "C" void func_0034C3D0(void* a);
struct E { char pad[0x50]; };
struct Obj { char pad[0x9C]; int f9c; char pad2[0x08]; char a8[0xC]; char b4[4]; u32 count; E* arr; };
extern "C" void func_003432D0(Obj* self) {
    u32 i;
    E** pp;
    char* m;
    E* e;
    u32 n;
    func_0034C230(self->a8);
    i = 0;
    goto test;
body:
    pp = &self->arr;
    e = *pp + i;
    m = (char*)e + 0xC;
    func_0034BD30(m);
    i++;
test:
    n = self->count;
    if (i < n) goto body;
    func_0034C3D0(self->b4);
    self->f9c = 0;
}
