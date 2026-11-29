#include "common.h"
void* operator new(unsigned int n);
class C_0084A6A0 { public: virtual ~C_0084A6A0() {} };
class C_0084A6B0 : public C_0084A6A0 { public: C_0084A6B0() {} virtual ~C_0084A6B0() {} };
extern "C" void func_000D15C0(const C_0084A6A0& e);
class C_0084A720 {
public:
    long use_count_;
    long weak_count_;
    C_0084A720() : use_count_(1), weak_count_(1) {}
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
class CC_00163E30 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual ~CC_00163E30(); char pad[0x58]; CC_00163E30(); };
class C_008527B0 : public CC_00163E30 { public: C_008527B0() {} virtual void v0(); };
class C_00852710 : public C_008527B0 { public: C_00852710() {} virtual void v0(); };
class C_00852740 : public C_0084A720 {
public:
    C_00852710* px_;
    C_00852740(C_00852710* p) : px_(p) {}
    virtual void dispose();
};
extern "C" void func_000E9D30(void* pn, C_00852710* a, C_00852710* b);
struct UnkSharedCount {
    C_0084A720* pi_;
    UnkSharedCount(C_00852710* p) : pi_(0) {
        pi_ = new C_00852740(p);
        if (pi_ == 0) {
            delete p;
            func_000D15C0(C_0084A6B0());
        }
    }
    UnkSharedCount(const UnkSharedCount& r) : pi_(r.pi_) {
        if (pi_ != 0) pi_->add_ref_copy();
    }
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr(C_00852710* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
    ~UnkSharedPtr() {}
};
struct E { char pad[0x18]; f32 f18; s32 i1C; };
extern "C" {
E* func_00164070(void* p);
f32 func_00164080(void* p);
UnkSharedPtr func_00163F80(void* self, UnkSharedPtr sp, f32 f);
}
extern "C" void func_002AB410(void* self) {
    E* e = func_00164070(self);
    if (func_00164080(self) <= e->f18 / (2.0f * (f32)e->i1C)) return;
    UnkSharedPtr p(new C_00852710);
    func_00163F80(self, p, 0.0f);
}
