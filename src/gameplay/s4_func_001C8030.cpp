#include "common.h"
struct A { char pad[0x170]; void* o; };
struct B { char pad[0x10]; u8 v; };
extern "C" int func_001E6A50(void*);
extern "C" void func_001E73D0(void*, u8);
extern "C" void func_001C8030(A* a, B* b) {
    if (func_001E6A50(a->o)) func_001E73D0(a->o, b->v);
}
