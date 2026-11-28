// Family template: e = func_00164070(); if (e->v28()) { if (e->u32@N0@ == 1) func_001620C0(e + @N1@, CO_@A0@_@A1@(D_@A2@[0]), 0.0f);
// else func_001620C0(e + @N1@, CO_@A0@_@A1@(D_@A3@[0]), 0.0f); } with the boost::shared_ptr results discarded. Roles UNKNOWN (TENTATIVE).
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
    void* get() const { return px; }
};
#endif
struct CO_@A0@_@A1@ {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CO_@A0@_@A1@(u32 a);
    ~CO_@A0@_@A1@();
};
struct W21Owner28Base {
    u8 unk0[0x1C];
};
struct W21Owner28 : W21Owner28Base {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual s32 v28();
};
extern u32 D_@A2@[];
extern u32 D_@A3@[];
extern "C" W21Owner28* func_00164070();
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_@A0@_@A1@& a, f32 f);
extern "C" void func_@SELF@() {
    W21Owner28* e = func_00164070();
    if (e->v28()) {
        if (*(u32*)((u8*)e + @N0@) == 1) {
            func_001620C0((u8*)e + @N1@, CO_@A0@_@A1@(D_@A2@[0]), 0.0f);
        } else {
            func_001620C0((u8*)e + @N1@, CO_@A0@_@A1@(D_@A3@[0]), 0.0f);
        }
    }
}
