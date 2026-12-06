#include "common.h"
class UnkVirt_001785D0 { public: char pad[0xC]; virtual void v0(int); };
struct A { UnkVirt_001785D0* o; int b; };
struct Z {};
extern "C" UnkVirt_001785D0* func_000D6BD0(int);
extern "C" UnkVirt_001785D0* CBitSet_unsigned_int_Construct(void*, int);
extern "C" void func_00178890(UnkVirt_001785D0*);
static inline UnkVirt_001785D0* mk(void* p, int b, Z) { return CBitSet_unsigned_int_Construct(p, b); }
extern "C" void func_001785D0(A* a) {
    UnkVirt_001785D0* p = func_000D6BD0(0x10);
    if (p) p = mk(p, a->b, Z());
    UnkVirt_001785D0* old = a->o;
    a->o = p;
    if (old) old->v0(1);
    func_00178890(a->o);
}
