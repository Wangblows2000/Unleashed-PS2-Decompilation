#include "common.h"
struct A0 { char p[0x20]; };
struct B0 { int x; };
struct D0 : A0, B0 {};
extern "C" void func_0016AA70(void*);
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void* func_0027D870(void*);
extern "C" void* CTrickJumpQTE_Construct(void*);
extern "C" void* func_0016C030(void*);
extern "C" void func_0027D8A0(void*, B0*, void*);
extern "C" void func_00189F80(void*, void*);
extern "C" void func_0027D0B0(void*, void*, void*);
extern "C" void func_0018A3E0(void*, void*);
extern "C" void func_0017ADB0(D0* self) {
    func_0016AA70(self);
    void* o = func_000D6BD0(0x1C);
    if (o) o = func_0027D870(o);
    void* r = func_0016C030(self);
    func_0027D8A0(o, self, r);
    func_00189F80(func_0016C030(self), o);
    void* o2 = func_000D6BD0(0x58);
    if (o2) o2 = CTrickJumpQTE_Construct(o2);
    func_0027D0B0(o2, self, func_0016C030(self));
    func_0018A3E0(func_0016C030(self), o2);
}
