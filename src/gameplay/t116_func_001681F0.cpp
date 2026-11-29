#include "common.h"
struct Cnt {
    long use; long weak;
    virtual void v0(); virtual void dispose(); virtual void destroy();
    void add() { use++; }
    void release() { if (--use == 0) { dispose(); if (--weak == 0) destroy(); } }
};
class UnkVirt_001681F0 { public: virtual void v0(); void* x4; int x8; int xC; };
struct SC {
    Cnt* pi;
    SC(const SC& o) : pi(o.pi) { if (pi != 0) pi->add(); }
    ~SC() { if (pi != 0) pi->release(); }
};
struct SP {
    UnkVirt_001681F0* px; SC pn;
    UnkVirt_001681F0* operator->() const { return px; }
};
struct CO_000F98C0_000D2760 {
    u32 f; u32 n; char* p;
    CO_000F98C0_000D2760(const CO_000F98C0_000D2760&);
    ~CO_000F98C0_000D2760();
};
typedef CO_000F98C0_000D2760 Str;
struct Pr { Str s; SP p; };
struct Pr2 { const Str s; SP p; Pr2(const Pr& o) : s(o.s), p(o.p) {} };
struct It { int a, b; };
extern "C" SP func_001681B0(SP);
extern "C" Pr func_00168430(Str, SP);
extern "C" It func_001694C0(void*, const Pr2&);
extern "C" void func_001681F0(char* self, Str name, SP sp) {
    sp->x8 = *(int*)(self + 0x10);
    sp->x4 = self;
    sp->xC = 0;
    sp->v0();
    func_001694C0(self + 0x1C, func_00168430(name, func_001681B0(sp)));
}
