#include "common.h"
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void CStateMachineBase_CStateBase_Construct(void*);
extern "C" u8 D_008534F0[];
extern "C" u8 D_008533B0[];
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
class UnkBase_002DEE50 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual ~UnkBase_002DEE50();
    char pad[0x5C - 4];
};
class UnkVirt_002DEE50 : public UnkBase_002DEE50 { public: virtual ~UnkVirt_002DEE50(); };
class C_008533E0 : public C_0084A720 {
public:
    UnkVirt_002DEE50* px;
    C_008533E0(UnkVirt_002DEE50* p) : px(p) {}
    virtual ~C_008533E0();
    virtual void dispose();
    virtual void destroy();
};
class C_0084A6A0 { public: virtual ~C_0084A6A0() {} };
class C_0084A6B0 : public C_0084A6A0 { public: virtual ~C_0084A6B0() {} };
extern "C" void func_000D15C0(const C_0084A6A0&);
extern "C" void func_000E9D30(void*, void*, void*);
struct SC {
    C_0084A720* pi;
    SC(UnkVirt_002DEE50* p) : pi(0) {
        pi = new C_008533E0(p);
        if (pi == 0) {
            delete p;
            func_000D15C0(C_0084A6B0());
        }
    }
    SC(const SC& o) : pi(o.pi) { if (pi != 0) pi->add(); }
    ~SC() { if (pi != 0) pi->release(); }
};
struct SP {
    UnkVirt_002DEE50* px; SC pn;
    SP(UnkVirt_002DEE50* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" void* func_00164070(void*);
extern "C" int func_0016E260(void*);
extern "C" SP func_00163F80(void*, SP, f32);
extern "C" void func_002DEE50(void* self) {
    if (!func_0016E260(func_00164070(func_00164070(self)))) return;
    UnkVirt_002DEE50* t;
    if ((t = (UnkVirt_002DEE50*)func_000D6BD0(0x5C)) != 0) {
        CStateMachineBase_CStateBase_Construct(t);
        *(void**)t = D_008534F0;
        *(void**)t = D_008533B0;
    }
    SP p(t);
    func_00163F80(self, p, 0.0f);
}
