#include "common.h"
class UnkVirt_0011D2B0 { public: virtual void v0(); virtual void v1(); s32 cnt; };
struct S { u32 flags; UnkVirt_0011D2B0* o; };
extern "C" UnkVirt_0011D2B0* func_00119400(void* t, s32 k);
extern "C" void func_001576B0(void* a, S* s);
extern "C" s32 func_0011D2B0(void* t) {
    S s;
    s.o = func_00119400(t, 1);
    s.flags = 0x05000002;
    func_001576B0(t, &s);
    if (s.flags & 0x08000000) {
        if (--s.o->cnt == 0) s.o->v1();
    }
    return 1;
}
