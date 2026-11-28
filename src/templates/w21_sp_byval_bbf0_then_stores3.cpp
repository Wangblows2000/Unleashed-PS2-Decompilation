// Family template: { sp = func_@A1@(self + 0xDB0); func_0010BBF0(self + 0x20, D_@A0@, @N1@, func_001ED750(D_@A3@, 0, 0), sp) } (boost::shared_ptr result copied into the by-value
// argument and both released); self->unk994->{unkB8,unkBC,unkC0} = {3.0f, 20.0f, 150.0f}; self->unkD6C = 0; self->unkD98 = 0. Roles UNKNOWN (TENTATIVE).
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
struct W21T { u8 padB8[0xB8]; f32 unkB8; f32 unkBC; f32 unkC0; };
struct W21S { u8 pad[0x994]; W21T* unk994; u8 pad998[0xD6C - 0x998]; u32 unkD6C; u8 padD70[0xD98 - 0xD70]; u32 unkD98; };
extern u8 D_@A0@[];
extern void* D_@A3@;
extern "C" void* func_001ED750(void* a, s32 b, s32 c);
extern "C" W21SpObj func_@A1@(void* p);
extern "C" void func_0010BBF0(void* p, const void* a, u32 b, void* c, W21SpObj sp);
extern "C" void func_@SELF@(W21S* self) {
    {
        W21SpObj sp = func_@A1@((u8*)self + 0xDB0);
        func_0010BBF0((u8*)self + 0x20, D_@A0@, @N1@, func_001ED750(D_@A3@, 0, 0), sp);
    }
    self->unk994->unkB8 = 3.0f;
    self->unk994->unkBC = 20.0f;
    self->unk994->unkC0 = 150.0f;
    self->unkD6C = 0;
    self->unkD98 = 0;
}
