// Family template: func_0010BD30(self + @N0@, D_@A0@, @N1@, func_001ED750(D_@A2@, 0, 0), sp = func_@A1@(), sp, 0.0f) with the boost::shared_ptr
// returned by func_@A1@ copied into the by-value argument and both released; then self->f32 @N2@ = 0.25f, self->u8 @N3@ = self->u8 @N4@ = 0. Roles UNKNOWN (TENTATIVE).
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
struct W21Obj { u32 unk0; };
struct W21SpObj { W21Obj* px; UnkSharedCount pn; };
extern u8 D_@A0@[];
extern void* D_@A2@;
extern "C" void* func_001ED750(void* a, s32 b, s32 c);
extern "C" W21SpObj func_@A1@();
extern "C" void func_0010BD30(void* p, const void* a, u32 b, void* c, W21SpObj sp, f32 f);
extern "C" void func_@SELF@(u8* self) {
    void* o = func_001ED750(D_@A2@, 0, 0);
    {
        W21SpObj sp = func_@A1@();
        func_0010BD30(self + @N0@, D_@A0@, @N1@, o, sp, 0.0f);
    }
    *(f32*)(self + @N2@) = 0.25f;
    self[@N3@] = 0;
    self[@N4@] = 0;
}
