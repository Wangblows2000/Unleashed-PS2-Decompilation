#include "common.h"
struct N32 { void* x; };
struct H32 { N32* n; };
struct S32 { char pad[0x1C]; H32* h; };
extern "C" void func_000F60E0(void*);
extern "C" void func_000D9510(void*);
extern "C" void func_000FCC00(void*);
class UnkVirt_00320250 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void* v7(); };
extern UnkVirt_00320250* D_00872CAC;
inline void* getx(N32* n) { return n ? n->x : 0; }
extern "C" void func_00320250(S32* self) {
    if (getx(self->h->n)) {
        func_000F60E0(getx(self->h->n));
    }
    if (self->h->n) {
        func_000D9510(D_00872CAC->v7());
        func_000FCC00(self->h->n);
    }
}
