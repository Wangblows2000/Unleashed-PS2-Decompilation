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
struct CC_0022CA80 {
    virtual ~CC_0022CA80();
    u32 unk4[51];
    u32 unkD0[8];
    CC_0022CA80(u32 a);
};
typedef CC_0022CA80 UnkObj;
struct C_0084A720 {
    long use_count_;
    long weak_count_;
    C_0084A720() : use_count_(1), weak_count_(1) {}
    virtual ~C_0084A720() {}
};
struct C_00850740 : C_0084A720 {
    UnkObj* px_;
    C_00850740(UnkObj* p) : px_(p) {}
    virtual ~C_00850740();
};
struct C_0084A6A0 {
    virtual ~C_0084A6A0() {}
};
struct C_0084A6B0 : C_0084A6A0 {
};
extern "C" {
int func_0022B6E0(void* p, u32 a, u32 b, u32 c, float f, u32 d, u32 e);
void func_000D15C0(const C_0084A6A0& e);
void func_000E9D30(void* pn, UnkObj* p, UnkObj* q);
}
struct UnkSharedPtr2 : UnkSharedPtr {
    UnkSharedPtr2(UnkObj* p) {
        px = p;
        pn.pi_ = 0;
        pn.pi_ = (UnkSpCountedBase*)new C_00850740(p);
        if (pn.pi_ == 0) {
            delete p;
            func_000D15C0(C_0084A6B0());
        }
        func_000E9D30(&pn, p, p);
    }
};
extern "C" UnkSharedPtr func_0022C6F0(u32 p0, u32 p1, u32 p2, u32 p3, float f, u32 p4, u32 p5) {
    UnkSharedPtr2 t(new UnkObj(p0));
    if (func_0022B6E0(&((UnkObj*)t.px)->unkD0, p1, p2, p3, f, p4, p5)) return t;
    return UnkSharedPtr();
}
