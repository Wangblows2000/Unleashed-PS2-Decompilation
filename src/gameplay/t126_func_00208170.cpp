#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
struct C_0084A720 {
    long use_count_;
    long weak_count_;
    C_0084A720() : use_count_(1), weak_count_(1) {}
    virtual ~C_0084A720() {}
    virtual void dispose();
    virtual void destroy();
    void add_ref_copy() { ++use_count_; }
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() { if (--weak_count_ == 0) destroy(); }
};
class CC_00163E30 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual ~CC_00163E30(); CC_00163E30(); };
class C_0084FCB0 : public CC_00163E30 { public: C_0084FCB0() {} virtual ~C_0084FCB0(); };
class C_0084FBE0 : public C_0084FCB0 { public: char pad[0x5C]; C_0084FBE0() {} virtual ~C_0084FBE0(); };
struct C_0084FC10 : C_0084A720 {
    C_0084FBE0* px_;
    C_0084FC10(C_0084FBE0* p) : px_(p) {}
    virtual ~C_0084FC10();
};
struct C_0084A6A0 { virtual ~C_0084A6A0() {} };
struct C_0084A6B0 : C_0084A6A0 {};
extern "C" void func_000D15C0(const C_0084A6A0& e);
extern "C" void func_000E9D30(void* pn, void* p, void* q);
struct SC {
    C_0084A720* pi_;
    SC(C_0084FBE0* p) : pi_(0) {
        pi_ = new C_0084FC10(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(C_0084A6B0());
        }
    }
    SC(const SC& r) : pi_(r.pi_) { if (pi_ != 0) pi_->add_ref_copy(); }
    ~SC() { if (pi_ != 0) pi_->release(); }
};
struct SP {
    C_0084FBE0* px;
    SC pn;
    SP(C_0084FBE0* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
};
extern "C" void* func_00164070(void* p);
extern "C" f32 func_00164080(void* p);
extern "C" void func_0018A3D0(f32 a, f32 b, void* p);
extern "C" SP func_00163F80(void* s, SP sp, f32 f);
extern "C" void func_00208170(void* self) {
    void* x = func_00164070(func_00164070(self));
    f32 r = (0.25f - func_00164080(self)) / 0.25f;
    f32 a = (1.0f < r) ? 1.0f : r;
    f32 b = (0.0f > a) ? 0.0f : a;
    func_0018A3D0(b + 0.075f * (1.0f - b), -1.0f, x);
    if (func_00164080(self) > 0.25f) {
        SP sp(new C_0084FBE0());
        func_00163F80(self, sp, 0.0f);
    }
}
