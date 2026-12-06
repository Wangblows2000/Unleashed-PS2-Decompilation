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
struct B1 { u8 pad1[0x20]; };
struct B2 { u8 pad2[4]; };
struct S : B1, B2 { u8 pad[0x11C - 0x24]; void* p11C; void* p120; u8 pad124[4]; UnkSharedPtr sp128; u8 pad130[8]; u8 b138; };
extern void* D_00872FF0;
extern void* D_00872FF4;
extern "C" u8 D_007C5F68[], D_007C5F50[];
extern "C" {
void func_001ED170(void* a, B2* b);
void func_00238EC0(void* p, void* a);
void func_00238FC0(void* p, void* a);
UnkSharedPtr func_00238C40(void* p);
void* __dynamic_cast(void* p, s32 a, void* t1, void* t2, s32 b);
s32 func_00239670(void* a, void* b, s32* out);
UnkSharedPtr func_0022C6F0(B2* base, void* x, void* g, void* c, s32 r, s32 t, f32 f);
}
static inline B2* base(S* s) { return s; }
extern "C" void func_0022ED70(S* self, void* a, void* b, void* c, void* d) {
    func_001ED170(a, base(self));
    func_00238EC0(self->p120, c);
    func_00238FC0(self->p120, d);
    void* x = __dynamic_cast(func_00238C40(self->p120).px, 0, D_007C5F68, D_007C5F50, 0);
    void* g = self->b138 ? D_00872FF4 : D_00872FF0;
    s32 t;
    s32 r = func_00239670(b, self->p11C, &t);
    self->sp128 = func_0022C6F0(base(self), x, g, c, r, t, 3.0f);
}
