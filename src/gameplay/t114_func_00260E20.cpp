#include "common.h"
struct C_0084A720 {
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
struct C_0084A6A0 {
    virtual ~C_0084A6A0() {}
};
struct C_0084A6B0 : C_0084A6A0 {
};
extern "C" void func_000D15C0(const C_0084A6A0& e);
class CC_00163E30 {
public:
    CC_00163E30();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual ~CC_00163E30();
    char pad[0x5C];
};
class C_00851950 : public CC_00163E30 {
public:
    C_00851950() {}
    virtual ~C_00851950();
};
class C_008518E0 : public C_00851950 {
public:
    C_008518E0() {}
    virtual ~C_008518E0();
};
struct C_00851930 : C_0084A720 {
    C_008518E0* px_;
    C_00851930(C_008518E0* p) : px_(p) {}
    virtual ~C_00851930();
    virtual void dispose();
};
extern "C" void func_000E9D30(void* pn, void* p, void* q);
struct UnkSharedCount {
    C_0084A720* pi_;
    UnkSharedCount(C_008518E0* p) : pi_(0) {
        pi_ = new C_00851930(p);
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
    UnkSharedPtr(C_008518E0* p) : px(p), pn(p) { func_000E9D30(&pn, p, p); }
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
};
extern "C" UnkSharedPtr func_00162200(void* p, UnkSharedPtr a, f32 f);
extern "C" void func_00170A40(void*);
extern "C" void func_00260E20(char* self) {
    func_00170A40(self);
    {
        UnkSharedPtr sp(new C_008518E0);
        func_00162200(self + 0x60, sp, 0.0f);
    }
    *(u8*)(self + 0xD0) = 0;
}
