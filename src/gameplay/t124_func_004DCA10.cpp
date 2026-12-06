#include "common.h"
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void CStateMachineBase_CStateBase_Construct(void*);
extern "C" u8 D_0085CD70[];
extern "C" u8 D_0085CC70[];
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
class C_0084A6A0 { public: virtual ~C_0084A6A0() {} };
class C_0084A6B0 : public C_0084A6A0 { public: virtual ~C_0084A6B0() {} };
class UnkVirt_004DCA10 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual ~UnkVirt_004DCA10();
    char pad[0x58];
};
typedef UnkVirt_004DCA10 C_0085CC70;
class C_0084A720 {
public:
    s64 use; s64 weak;
    C_0084A720() : use(1), weak(1) {}
    virtual ~C_0084A720(); virtual void dispose(); virtual void destroy();
    void release() { if (--use == 0) { dispose(); if (--weak == 0) destroy(); } }
};
class C_0085CCA0 : public C_0084A720 {
public:
    C_0085CC70* ptr;
    C_0085CCA0(C_0085CC70* p) : ptr(p) {}
    virtual ~C_0085CCA0() {}
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
extern "C" void func_000D15C0(const C_0084A6A0&);
struct Count {
    C_0084A720* pi;
    Count(C_0085CC70* p) : pi(0) {
        pi = new C_0085CCA0(p);
        if (pi == 0) { delete p; func_000D15C0(C_0084A6B0()); }
    }
    Count(const Count& r) : pi(r.pi) { if (pi) pi->use++; }
    ~Count() { if (pi) pi->release(); }
};
extern "C" void func_000E9D30(Count*, C_0085CC70*, C_0085CC70*);
struct SP {
    C_0085CC70* px; Count pn;
    SP(C_0085CC70* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
    SP(const SP& o) : px(o.px), pn(o.pn) {}
};
struct E { char pad[0x1A4]; f32 f1A4; };
struct O { char pad[0x60]; char m60[0x10]; };
extern "C" {
E* func_00164070(void*);
C_0084A2C0 func_0016DE60(E*);
C_0084A2C0 func_000ED2F0(void*, C_0084A2C0*);
f32 func_001F93A0(C_0084A2C0*);
SP func_00163F80(O*, SP, f32);
void func_001856E0(E*, s32);
}
extern "C" void func_004DCA10(O* self) {
    C_0085CC70* obj;
    E* e = func_00164070(func_00164070(self));
    bool near;
    {
        C_0084A2C0 p = func_0016DE60(e);
        C_0084A2C0 d = func_000ED2F0(self->m60, &p);
        E* o = func_00164070(self);
        near = func_001F93A0(&d) < o->f1A4;
    }
    if (near) {
        {
        if ((obj = (C_0085CC70*)func_000D6BD0(0x5C)) != 0) {
            CStateMachineBase_CStateBase_Construct(obj);
            *(void**)obj = D_0085CD70;
            *(void**)obj = D_0085CC70;
        }
        SP sp(obj);
        func_00163F80(self, sp, 0.0f);
        }
        func_001856E0(e, 0x53);
        func_001856E0(e, 0x14);
    }
}
