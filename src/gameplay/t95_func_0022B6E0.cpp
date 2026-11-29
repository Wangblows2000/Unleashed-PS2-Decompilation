#include "common.h"
struct UnkSpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~UnkSpCountedBase();
    virtual void dispose() = 0;
    virtual void destroy();
    void add_ref_copy() { ++use_count_; }
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_add_ref() { ++weak_count_; }
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
struct UnkSharedCount {
    UnkSpCountedBase* pi_;
    UnkSharedCount() : pi_(0) {}
    UnkSharedCount(const UnkSharedCount& r) : pi_(r.pi_) {
        if (pi_ != 0) pi_->add_ref_copy();
    }
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
    UnkSharedCount& operator=(const UnkSharedCount& r) {
        UnkSpCountedBase* tmp = r.pi_;
        if (tmp != pi_) {
            if (tmp != 0) tmp->add_ref_copy();
            if (pi_ != 0) pi_->release();
            pi_ = tmp;
        }
        return *this;
    }
    void swap(UnkSharedCount& r) {
        UnkSpCountedBase* tmp = r.pi_;
        r.pi_ = pi_;
        pi_ = tmp;
    }
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
};
struct M;
extern "C" void func_001FA490(M* d, const M* s);
struct M { char b[0x40]; } __attribute__((aligned(16)));
class UnkVirt_0022B6E0 { public: virtual void v0(); virtual void v1(M* m); };
struct P { char pad[8]; s32 n8; };
extern "C" M D_007C2DE0;
extern "C" UnkSharedPtr func_0022B6B0();
extern "C" void func_0022B0A0(void* s, void* a, void* b, M* m, s32 c, void* d);
extern "C" void func_0022A960(void* s, void* a, void* b, M* m, f32 f, s32 c, void* d);
extern "C" s32 func_0022B6E0(UnkVirt_0022B6E0* s, void* a, void* b, const M* mat, f32 f, s32 c, void* d) {
    UnkSharedPtr sp = func_0022B6B0();
    M m1;
    M m2;
    if (c) {
        func_001FA490(&m1, &D_007C2DE0);
        func_001FA490(&m2, mat);
    } else {
        func_001FA490(&m1, mat);
        func_001FA490(&m2, &D_007C2DE0);
    }
    if (((P*)sp.px)->n8 == 2) func_0022B0A0(s, a, b, &m1, c, d);
    else func_0022A960(s, a, b, &m1, f, c, d);
    s->v1(&m2);
    return 1;
}
