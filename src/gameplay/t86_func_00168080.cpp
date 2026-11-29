#include "common.h"
struct CB {
    long use; long weak;
    virtual ~CB(); virtual void dispose(); virtual void destroy();
    void add_ref() { ++use; }
    void release() { if (--use == 0) { dispose(); if (--weak == 0) destroy(); } }
};
struct SC {
    CB* pi;
    SC(const SC& r) : pi(r.pi) { if (pi) pi->add_ref(); }
    ~SC() { if (pi) pi->release(); }
};
struct Obj168080;
struct Self168080;
struct Obj168080 { virtual void v0(); Self168080* w4; s32 w8; s32 wC; };
struct SPt { Obj168080* px; SC pn; };
struct It { void* p; It(void* q) : p(q) {} It(const It& o) : p(o.p) {} };
struct Self168080 { char pad[0x10]; s32 w10; char pad14[0x2C - 0x14]; s32 cnt; char head[4]; };
extern "C" SPt func_001681B0(SPt);
extern "C" It func_001691D0(s32* l, It pos, const SPt& v);
extern "C" void func_00168080(Self168080* self, SPt sp) {
    sp.px->w8 = self->w10;
    sp.px->w4 = self;
    sp.px->wC = 0;
    sp.px->v0();
    func_001691D0(&self->cnt, It(self->head), func_001681B0(sp));
}
