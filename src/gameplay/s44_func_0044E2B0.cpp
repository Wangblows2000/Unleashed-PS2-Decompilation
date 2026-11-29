#include "common.h"
class UnkVirt_0044E2B0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void* v7(); };
struct S44Q { char pad[0x130]; void** pp; };
extern "C" UnkVirt_0044E2B0* D_00872CAC;
extern "C" void func_000F60E0(void*);
extern "C" void func_000D9510(void*);
extern "C" void func_000FCC00(void*);
static inline void* dd(void** t) { void* a = *t; return a ? *(void**)a : 0; }
extern "C" void func_0044E2B0(S44Q* self) {
    if (dd(self->pp)) {
        func_000F60E0(dd(self->pp));
    }
    if (*self->pp) {
        func_000D9510(D_00872CAC->v7());
        func_000FCC00(*self->pp);
    }
}
