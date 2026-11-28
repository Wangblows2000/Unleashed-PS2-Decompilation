// Family template: sp = func_@A2@(self->word4); return (u8)sp->v2(f, t1, a, t2) with two C_@A1@ temporaries (vptr at +0xC) initialised by func_@A0@; sp released afterwards. Roles UNKNOWN (TENTATIVE).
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
#ifndef DEF_C_@A1@_TMP
#define DEF_C_@A1@_TMP
struct C_@A1@ {
    f32 x, y, z;
    virtual ~C_@A1@() {}
};
#endif
struct W21Obj {
    virtual void v0();
    virtual void v1();
    virtual u8 v2(f32 f, const C_@A1@& b, s32 a, const C_@A1@& c);
};
struct W21SpObj {
    W21Obj* px;
    UnkSharedCount pn;
    W21Obj* operator->() const { return px; }
};
extern "C" void func_@A0@(C_@A1@* p);
extern "C" W21SpObj func_@A2@(u32 a);
extern "C" u8 func_@SELF@(u8* self, s32 a, f32 f) {
    C_@A1@ t1;
    func_@A0@(&t1);
    C_@A1@ t2;
    func_@A0@(&t2);
    return func_@A2@(*(u32*)(self + 4))->v2(f, t1, a, t2);
}
