#include "common.h"
class UnkVirt_0039BE20 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); char pad[0x13C - 4]; void* f13C; };
extern "C" void func_0039C8B0(UnkVirt_0039BE20* p);
extern "C" void func_000D6700(void* p);
extern "C" void NNOptMotionObject_vfunc01(UnkVirt_0039BE20* p) {
    func_0039C8B0(p);
    p->v3();
    if (p->f13C) { func_000D6700(p->f13C); p->f13C = 0; }
}
/* NNOptMotionObject_vfunc01 was func_0039BE20 (address 0x0039BE20); evidence: analysis/naming/names.csv */
