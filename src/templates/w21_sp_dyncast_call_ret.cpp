// Family template: sp-temp = func_@A0@(self); o = func_00539940(sp.px, 0, D_@A1@, D_@A2@, 0) (__dynamic_cast-like runtime call, name unknown); return func_@A3@(a, o, b, self + @N0@, c, d, f) (boost::shared_ptr returned by hidden pointer). Roles UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W8_SP
#define DEF_W8_SP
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
template <class T> inline void unk_swap(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr() : px(0), pn() {}
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
    UnkSharedPtr(void* p, const UnkSharedCount& c) : px(p), pn(c) {}
    UnkSharedPtr& operator=(const UnkSharedPtr& r) {
        px = r.px;
        pn = r.pn;
        return *this;
    }
    void swap(UnkSharedPtr& o) {
        unk_swap(px, o.px);
        pn.swap(o.pn);
    }
    void reset() { UnkSharedPtr().swap(*this); }
};
#endif
extern u8 D_@A1@[];
extern u8 D_@A2@[];
extern "C" UnkSharedPtr func_@A0@(u8* self);
extern "C" void* func_00539940(void* p, s32 a, void* b, void* c, s32 d);
extern "C" UnkSharedPtr func_@A3@(u32 a, void* o, u32 b, void* c, u32 d, u32 e, f32 f);
extern "C" UnkSharedPtr func_@SELF@(u8* self, u32 a, u32 b, u32 c, u32 d, f32 f) {
    void* o = func_00539940(func_@A0@(self).px, 0, D_@A1@, D_@A2@, 0);
    UnkSharedPtr r = func_@A3@(a, o, b, self + @N0@, c, d, f);
    return r;
}
