#include "common.h"
struct S44I { char pad[0x170]; u32 n; char pad2[4]; char* b; char sub[0x1C]; char* a; };
extern "C" void func_000D9530(void*);
extern "C" void func_000D9CF0(void*, void*, s32, s32);
extern "C" void func_004492F0(S44I* self) {
    u32 i;
    func_000D9530(self->sub);
    i = 0;
    goto test;
body:
    func_000D9CF0(self->a + (i << 6), self->b + (i << 5), 0x107, 0);
    i++;
test:
    if (i < self->n) goto body;
}
