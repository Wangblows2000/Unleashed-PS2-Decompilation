#include "common.h"
class UnkVirt_0013EDF0 { public: virtual void v0(int); char pad[8]; int flags; struct { char p[8]; int z; } *o; };
extern "C" void __dla__FPv_thunk(void*, int);
extern "C" void SQWeakRef_vfunc01(UnkVirt_0013EDF0* a) {
    if (a->flags & 0x08000000) a->o->z = 0;
    a->v0(-1);
    __dla__FPv_thunk(a, 0x14);
}
/* SQWeakRef_vfunc01 was func_0013EDF0 (address 0x0013EDF0); evidence: analysis/naming/names.csv */
