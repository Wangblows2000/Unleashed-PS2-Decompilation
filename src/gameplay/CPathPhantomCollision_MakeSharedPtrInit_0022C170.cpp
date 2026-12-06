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
struct CC_CPathPhantomCollision {
    virtual ~CC_CPathPhantomCollision();
    u32 unk4[14];
    u32 unk3C[5];
    CC_CPathPhantomCollision(u32 a);
};
typedef CC_CPathPhantomCollision UnkObj;
struct boost_detail_sp_counted_base {
    long use_count_;
    long weak_count_;
    boost_detail_sp_counted_base() : use_count_(1), weak_count_(1) {}
    virtual ~boost_detail_sp_counted_base() {}
};
struct boost_detail_sp_counted_impl_p_CPathPhantomCollision : boost_detail_sp_counted_base {
    UnkObj* px_;
    boost_detail_sp_counted_impl_p_CPathPhantomCollision(UnkObj* p) : px_(p) {}
    virtual ~boost_detail_sp_counted_impl_p_CPathPhantomCollision();
};
struct std_exception {
    virtual ~std_exception() {}
};
struct std_bad_alloc : std_exception {
};
extern "C" {
int func_0022B6E0(void* p, u32 a, u32 b, u32 c, float f, u32 d, u32 e);
void func_000D15C0(const std_exception& e);
void func_000E9D30(void* pn, UnkObj* p, UnkObj* q);
}
struct UnkSharedPtr2 : UnkSharedPtr {
    UnkSharedPtr2(UnkObj* p) {
        px = p;
        pn.pi_ = 0;
        pn.pi_ = (UnkSpCountedBase*)new boost_detail_sp_counted_impl_p_CPathPhantomCollision(p);
        if (pn.pi_ == 0) {
            delete p;
            func_000D15C0(std_bad_alloc());
        }
        func_000E9D30(&pn, p, p);
    }
};
extern "C" UnkSharedPtr CPathPhantomCollision_MakeSharedPtrInit(u32 p0, u32 p1, u32 p2, u32 p3, float f, u32 p4, u32 p5) {
    UnkSharedPtr2 t(new UnkObj(p0));
    if (func_0022B6E0(&((UnkObj*)t.px)->unk3C, p1, p2, p3, f, p4, p5)) return t;
    return UnkSharedPtr();
}
/* CPathPhantomCollision_MakeSharedPtrInit was func_0022C170 (address 0x0022C170); evidence: analysis/naming/names.csv */
