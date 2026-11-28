// Family template: { sp = func_@A1@(self + @N2@); func_0010BBF0(self + @N0@, D_@A0@, @N1@, func_001ED750(D_@A3@, 0, 0), sp) } (boost::shared_ptr result copied into the by-value
// argument and both released); func_@A2@(self->word@N4@, @N3@, 0, 0.0f); self->word@N5@ = 1; returns true. Roles UNKNOWN (TENTATIVE).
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
extern void* D_@A3@;
extern "C" void* func_001ED750(void* a, s32 b, s32 c);
extern "C" W21SpObj func_@A1@(void* p);
extern "C" void func_0010BBF0(void* p, const void* a, u32 b, void* c, W21SpObj sp);
extern "C" void func_@A2@(u32 a, s32 b, s32 c, f32 f);
extern "C" bool func_@SELF@(u8* self) {
    {
        W21SpObj sp = func_@A1@(self + @N2@);
        func_0010BBF0(self + @N0@, D_@A0@, @N1@, func_001ED750(D_@A3@, 0, 0), sp);
    }
    func_@A2@(*(u32*)(self + @N4@), @N3@, 0, 0.0f);
    *(u32*)(self + @N5@) = 1;
    return true;
}
