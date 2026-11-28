#include "common.h"
class UnkVirt_0013EDF0 { public: virtual void v0(int); char pad[8]; int flags; struct { char p[8]; int z; } *o; };
extern "C" void func_0013EB70(void*, int);
extern "C" void func_0013EDF0(UnkVirt_0013EDF0* a) {
    if (a->flags & 0x08000000) a->o->z = 0;
    a->v0(-1);
    func_0013EB70(a, 0x14);
}
