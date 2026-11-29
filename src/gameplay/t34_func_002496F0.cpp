#include "common.h"
struct A { char pad[0x20]; };
struct B { s32 x; };
struct D : public A, public B { char pad2[0x14D0 - 0x24]; char m[4]; };
extern "C" void func_002AD7F0(void* m, B* b);
extern "C" void func_002496F0(D* d) { func_002AD7F0(d->m, d); }
