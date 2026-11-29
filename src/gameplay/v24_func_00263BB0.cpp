#include "common.h"
extern "C" {
void* func_000D6BD0(unsigned);
void func_000D15C0(void*);
void func_000E9D30(void*, void*, void*);
void* func_00164070(void*);
void* func_00170A40(void*);
void func_00263F70(void*);
s32 func_00182E60(void*);
f32 func_0017F480(void*);
f32 func_00164080(void*);
s32 func_00184EC0(void*, f32);
void func_001F94C0(void*);
}
void* operator new(unsigned n) { return func_000D6BD0(n); }
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    virtual ~C_0084A2C0() {}
};
class CC_00163E30 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual ~CC_00163E30(); CC_00163E30(); char pad[0x58]; };
class C_00851950 : public CC_00163E30 { public: C_00851950() {} virtual ~C_00851950() {} };
class C_008518E0 : public C_00851950 { public: C_008518E0() {} virtual ~C_008518E0() {} char pad2[4]; };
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
class C_00851930 : public C_0084A720 { public: C_008518E0* p; C_00851930(C_008518E0* q) { p = q; } virtual ~C_00851930() {} virtual void dispose(); };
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
    UnkSharedPtr(C_008518E0* t) {
        px = t;
        pn.pi_ = 0;
        pn.pi_ = new C_00851930(t);
        if (!pn.pi_) {
            delete t;
            C_0084A6B0 e;
        }
        func_000E9D30(&pn, t, t);
    }
};
extern "C" UnkSharedPtr func_001847F0(void*);
extern "C" void func_00238480(void*, C_0084A2C0*);
extern "C" C_0084A2C0 func_000ED2F0(const C_0084A2C0&, void*);
extern "C" f32 func_001F93B0(const C_0084A2C0*);
extern "C" UnkSharedPtr func_00163F80(void* self, UnkSharedPtr p, f32 f);
extern "C" void func_00263BB0(char* self) {
    void* a = func_00164070(self);
    func_00263F70(a);
    if (func_00182E60(func_00170A40(a))) {
        *(f32*)(self + 0x5C) = 0.0f;
    } else {
        *(f32*)(self + 0x5C) += func_0017F480(func_00170A40(a));
    }
    if (func_00164080(self) <= 1.0f && *(f32*)(self + 0x5C) <= 0.1f) return;
    if (func_00184EC0(func_00170A40(a), 20.0f)) {
        void* o;
        {
            UnkSharedPtr t = func_001847F0(func_00170A40(a));
            o = t.px;
        }
        C_0084A2C0 v;
        func_00238480(o, &v);
        if (func_001F93B0(&func_000ED2F0(v, self + 0x60)) > 0.25f) {
            UnkSharedPtr p(new C_008518E0);
            func_00163F80(self, p, 0.0f);
            return;
        }
    }
}
