#include "common.h"
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void CStateMachineBase_CStateBase_Construct(void*);
extern "C" u8 D_008527B0[];
extern "C" u8 D_00852760[];
class C_0084A720 {
public:
    long use; long weak;
    C_0084A720() : use(1), weak(1) {}
    virtual ~C_0084A720();
    virtual void dispose();
    virtual void destroy();
    void add() { use++; }
    void release() { if (--use == 0) { dispose(); if (--weak == 0) destroy(); } }
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
class UnkBase_002AB750 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual ~UnkBase_002AB750();
    char pad[0x5C - 4];
};
class UnkVirt_002AB750 : public UnkBase_002AB750 { public: virtual ~UnkVirt_002AB750(); };
class C_00852790 : public C_0084A720 {
public:
    UnkVirt_002AB750* px;
    C_00852790(UnkVirt_002AB750* p) : px(p) {}
    virtual ~C_00852790();
    virtual void dispose();
    virtual void destroy();
};
class C_0084A6A0 { public: virtual ~C_0084A6A0() {} };
class C_0084A6B0 : public C_0084A6A0 { public: virtual ~C_0084A6B0() {} };
extern "C" void func_000D15C0(const C_0084A6A0&);
extern "C" void func_000E9D30(void*, void*, void*);
struct SC {
    C_0084A720* pi;
    SC(UnkVirt_002AB750* p) : pi(0) {
        pi = new C_00852790(p);
        if (pi == 0) {
            delete p;
            func_000D15C0(C_0084A6B0());
        }
    }
    SC(const SC& o) : pi(o.pi) { if (pi != 0) pi->add(); }
    ~SC() { if (pi != 0) pi->release(); }
};
struct SP {
    UnkVirt_002AB750* px; SC pn;
    SP(UnkVirt_002AB750* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
struct O { char p0[0x14]; f32 m14; f32 m18; s32 m1C; char p1[0x30 - 0x20]; f32 m30; char p2[0x54 - 0x34]; s32 m54; };
extern "C" O* func_00164070(void*);
extern "C" f32 func_00164080(void*);
extern "C" void func_00163ED0(void*);
extern "C" SP func_00163F80(void*, SP, f32);
extern "C" void func_002AB750(void* self) {
    O* o = func_00164070(self);
    if (func_00164080(self) <= o->m18 / (2.0f * o->m1C)) return;
    o->m14 -= o->m30;
    if (--o->m54 <= 0) {
        func_00163ED0(self);
        return;
    }
    UnkVirt_002AB750* t;
    if ((t = (UnkVirt_002AB750*)func_000D6BD0(0x5C)) != 0) {
        CStateMachineBase_CStateBase_Construct(t);
        *(void**)t = D_008527B0;
        *(void**)t = D_00852760;
    }
    SP p(t);
    func_00163F80(self, p, 0.0f);
}
