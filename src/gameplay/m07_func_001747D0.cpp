#include "common.h"
extern "C" {
void* func_000D6BD0(unsigned);
void func_000D15C0(void*);
void func_000E9D30(void*, void*, void*);
void* func_00164070(void*);
void* func_00170A40(void*);
void func_00174CC0(void*, s32, f32);
f32 func_00184230(void*);
f32 func_0017F480(void*);
}
void* operator new(unsigned n) { return func_000D6BD0(n); }
class CC_00163E30 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual ~CC_00163E30(); CC_00163E30(); char pad[0x58]; };
class C_0084BB70 : public CC_00163E30 { public: C_0084BB70() {} virtual ~C_0084BB70() {} };
class C_0084BAD0 : public C_0084BB70 { public: C_0084BAD0() {} virtual ~C_0084BAD0() {} };
class C_0084A720 {
public:
    long use_count_;
    long weak_count_;
    C_0084A720() { use_count_ = 1; weak_count_ = 1; }
    virtual ~C_0084A720() {}
    virtual void dispose() = 0;
    virtual void destroy();
    void add_ref_copy() { ++use_count_; }
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
class C_0084BB50 : public C_0084A720 { public: C_0084BAD0* p; C_0084BB50(C_0084BAD0* q) { p = q; } virtual ~C_0084BB50() {} virtual void dispose(); };
class C_0084A6A0 { public: virtual ~C_0084A6A0() {} };
class C_0084A6B0 : public C_0084A6A0 { public: virtual ~C_0084A6B0() { func_000D15C0(this); } };
struct UnkSharedCount {
    C_0084A720* pi_;
    UnkSharedCount(const UnkSharedCount& r) : pi_(r.pi_) {
        if (pi_ != 0) pi_->add_ref_copy();
    }
    UnkSharedCount() {}
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
    UnkSharedPtr(C_0084BAD0* t) {
        px = t;
        pn.pi_ = 0;
        pn.pi_ = new C_0084BB50(t);
        if (!pn.pi_) {
            delete t;
            C_0084A6B0 e;
        }
        func_000E9D30(&pn, t, t);
    }
};
extern "C" f32 D_00870B04;
extern "C" f32 D_0087024C;
extern "C" f32 D_00870B08;
extern "C" UnkSharedPtr func_00163F80(void* self, UnkSharedPtr p, f32 f);
extern "C" void func_001747D0(char* self) {
    void* b;
    void* a = func_00164070(self);
    b = func_00170A40(a);
    func_00174CC0(a, 0, D_00870B04);
    if (func_00184230(b) < D_0087024C * D_00870B04) goto zero;
    {
        *(f32*)(self + 0x5C) += func_0017F480(b);
        if (*(f32*)(self + 0x5C) > D_00870B08) {
            UnkSharedPtr p(new C_0084BAD0);
            func_00163F80(self, p, 0.0f);
        }
    }
    return;
zero:
    *(f32*)(self + 0x5C) = 0.0f;
}
