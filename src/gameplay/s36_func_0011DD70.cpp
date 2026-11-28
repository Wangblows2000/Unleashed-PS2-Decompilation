#include "common.h"
struct S36A { char pad[0x34]; s32 n; };
struct S36N { s32 a; s32 b; };
struct S36O { char pad[0x18]; };
struct S36T { char pad[0x4]; S36O* o; };
extern "C" S36N* func_00157790(S36A*, s32);
extern "C" void func_0011E0E0(void*, S36N*);
extern "C" void func_0011DE20(void*, s32, void*);
extern "C" void func_001162C0(void*, s32);
extern "C" s32 func_0011DD70(S36A* self) {
    char buf[8];
    S36N* a = func_00157790(self, self->n);
    S36N* b = func_00157790(self, self->n + 1);
    S36N* c = func_00157790(self, self->n + 2);
    char* o = *(char**)((char*)a + 4);
    func_0011E0E0(buf, c);
    s32 v;
    if (b->a == 0x05000004) v = (s32)*(f32*)&b->b;
    else v = b->b;
    func_0011DE20(o + 0x18, v, buf);
    func_001162C0(buf, -1);
    return 0;
}
