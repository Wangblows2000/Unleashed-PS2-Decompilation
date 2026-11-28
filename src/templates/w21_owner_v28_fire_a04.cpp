// Family template: self->unk5C += func_001EC4E0(func_001640A0(self)); e = func_00164070() (owner, vptr at +0x1C);
// if (e->v28()) func_001620C0(e + 0xA04, CO_@A0@_@A1@(D_@A2@[0]), 0.0f) with the boost::shared_ptr result discarded.
// CO: unknown 12-byte temporary. Roles UNKNOWN (TENTATIVE).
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
#ifndef DEF_W21_OWNER28
#define DEF_W21_OWNER28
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
    u8 unk20[0xA04 - 0x20];
    u8 unkA04[16];
};
struct W21Self { u8 unk0[0x5C]; f32 unk5C; };
#endif
extern u32 D_@A2@[];
extern "C" W21Owner28* func_00164070();
extern "C" f32 func_001640A0(void* p);
extern "C" f32 func_001EC4E0(f32 f);
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_@A0@_@A1@& a, f32 f);
extern "C" void func_@SELF@(W21Self* self) {
    W21Owner28* e = func_00164070();
    self->unk5C = self->unk5C + func_001EC4E0(func_001640A0(self));
    if (e->v28()) {
        func_001620C0(e->unkA04, CO_@A0@_@A1@(D_@A2@[0]), 0.0f);
    }
}
