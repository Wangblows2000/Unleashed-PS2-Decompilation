#include "common.h"
struct C_0084A720 {
    long use_count_;
    long weak_count_;
    C_0084A720() : use_count_(1), weak_count_(1) {}
    virtual ~C_0084A720() {}
    virtual void dispose();
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            if (--weak_count_ == 0) destroy();
        }
    }
};
struct C_0084A6A0 {
    virtual ~C_0084A6A0() {}
};
struct C_0084A6B0 : C_0084A6A0 {
};
extern "C" void func_001F94C0(void*);
class C_0084A2C0 { public: char pad[0xC]; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
extern "C" {
void func_000D15C0(const C_0084A6A0& e);
void* func_000D6BD0(unsigned int);
void func_000E9D30(void* pn, void* p, void* q);
}
extern "C" void CStateMachineBase_CStateBase_Construct(void*);
extern "C" u8 D_00851950[];
extern "C" u8 D_00851890[];
struct CC_00163E30 { virtual void v0(); virtual void v1(); virtual void v2(); virtual ~CC_00163E30(); char pad[0x58]; CC_00163E30(); };
struct C_00851950 : CC_00163E30 { C_00851950() {} virtual ~C_00851950(); };
struct C_00851890 : C_00851950 {
    C_00851890() {}
    virtual ~C_00851890();
    static void* operator new(unsigned int, void* p) { return p; }
};
struct C_008518C0 : C_0084A720 {
    C_00851890* px_;
    C_008518C0(C_00851890* p) : px_(p) {}
    virtual ~C_008518C0();
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct SC {
    C_0084A720* pi_;
    SC() {}
    SC(const SC& r) : pi_(r.pi_) { if (pi_) pi_->use_count_++; }
    ~SC() { if (pi_) pi_->release(); }
};
struct SP { void* px; SC pn; };
struct SPD {
    C_00851890* px;
    SC pn;
    SPD(C_00851890* p) : px(p) {
        pn.pi_ = 0;
        pn.pi_ = new C_008518C0(p);
        if (pn.pi_ == 0) {
            delete p;
            func_000D15C0(C_0084A6B0());
        }
        func_000E9D30(&pn, p, p);
    }
};
extern "C" {
int func_00164070();
void func_00263F70(int);
int func_00170A40(int);
SP func_001847F0(int);
SP func_00184820(int);
C_0084A2C0 func_00263330(int);
C_0084A2C0 func_00263370(int);
f32 func_0017F480(int);
C_0084A2C0 func_0016F6D0(const C_0084A2C0&, f32);
C_0084A2C0 func_000ED300(const C_0084A2C0&, const C_0084A2C0&);
C_0084A2C0 func_000ED2F0(const C_0084A2C0&, const C_0084A2C0&);
void func_00238480(void*, C_0084A2C0*);
C_0084A2C0 func_002633B0(int);
int func_00182E60(int);
f32 func_001F9300(const C_0084A2C0&, const C_0084A2C0&);
SP func_00163F80(void*, f32, SPD);
}

static inline void Spawn(void* a) {
    C_00851890* p;
    if ((p = (C_00851890*)func_000D6BD0(0x5C)) != 0) {
        CStateMachineBase_CStateBase_Construct(p);
        *(void**)p = D_00851950;
        *(void**)p = D_00851890;
    }
    SPD sp(p);
    func_00163F80(a, 0.0f, sp);
}

extern "C" void func_00263400(void* a) {
    int s = func_00164070();
    func_00263F70(s);
    void* q = func_001847F0(func_00170A40(s)).px;
    func_00184820(func_00170A40(s));
    C_0084A2C0 b = func_000ED300(func_00263330(s), func_0016F6D0(func_00263370(s), func_0017F480(func_00170A40(s))));
    C_0084A2C0 c;
    func_00238480(q, &c);
    C_0084A2C0 d = func_002633B0(s);
    if (!func_00182E60(func_00170A40(s))) {
        bool far = func_001F9300(d, func_000ED2F0(c, b)) > 1.0f;
        if (far) Spawn(a);
    }
}
