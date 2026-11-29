#include "common.h"
class UnkVirt_0011AAD0 { public: virtual void v0(); virtual void v1(); s32 ref; };
struct Raw11A { u32 f; UnkVirt_0011AAD0* p; };
struct Ref11A {
    u32 f; UnkVirt_0011AAD0* p;
    Ref11A(const Raw11A& r) : f(r.f), p(r.p) { if (f & 0x08000000) p->ref++; }
    Ref11A(const Ref11A& o);
    ~Ref11A() { if (f & 0x08000000) { if (--p->ref == 0) p->v1(); } }
};
extern "C" void func_001576B0(void*, Ref11A*);
extern "C" void func_0011AAD0(void* a, Raw11A r) {
    Ref11A t(r);
    func_001576B0(a, &t);
}
