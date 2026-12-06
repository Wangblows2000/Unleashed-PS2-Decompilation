#include "common.h"
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void CStateMachineBase_CStateBase_Construct(void*);
extern "C" u8 D_008534F0[];
extern "C" u8 D_00853400[];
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
class UnkBase_002DEB70 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual ~UnkBase_002DEB70();
    char pad[0x5C - 4];
};
class UnkVirt_002DEB70 : public UnkBase_002DEB70 { public: virtual ~UnkVirt_002DEB70(); };
class C_00853430 : public C_0084A720 {
public:
    UnkVirt_002DEB70* px;
    C_00853430(UnkVirt_002DEB70* p) : px(p) {}
    virtual ~C_00853430();
    virtual void dispose();
    virtual void destroy();
};
class C_0084A6A0 { public: virtual ~C_0084A6A0() {} };
class C_0084A6B0 : public C_0084A6A0 { public: virtual ~C_0084A6B0() {} };
extern "C" void func_000D15C0(const C_0084A6A0&);
extern "C" void func_000E9D30(void*, void*, void*);
struct SC {
    C_0084A720* pi;
    SC(UnkVirt_002DEB70* p) : pi(0) {
        pi = new C_00853430(p);
        if (pi == 0) {
            delete p;
            func_000D15C0(C_0084A6B0());
        }
    }
    SC(const SC& o) : pi(o.pi) { if (pi != 0) pi->add(); }
    ~SC() { if (pi != 0) pi->release(); }
};
struct SP {
    UnkVirt_002DEB70* px; SC pn;
    SP(UnkVirt_002DEB70* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" f32 func_00164080(void*);
extern "C" SP func_00163F80(void*, SP, f32);
extern "C" void func_002DEB70(void* self) {
    if (func_00164080(self) <= 0.5f) return;
    UnkVirt_002DEB70* t;
    if ((t = (UnkVirt_002DEB70*)func_000D6BD0(0x5C)) != 0) {
        CStateMachineBase_CStateBase_Construct(t);
        *(void**)t = D_008534F0;
        *(void**)t = D_00853400;
    }
    SP p(t);
    func_00163F80(self, p, 0.0f);
}
