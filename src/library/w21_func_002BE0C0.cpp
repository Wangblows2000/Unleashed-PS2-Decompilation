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
struct W21Obj { u8 pad[0x10]; u32 unk10; };
struct W21SpObj { W21Obj* px; UnkSharedCount pn; W21Obj* operator->() const { return px; } };
struct W21S { u8 pad[0x118]; u32 unk118; u8 pad2[0x1B8 - 0x11C]; s32 unk1B8; };
extern u8 D_007CE3A0[];
extern "C" W21SpObj Message_MsgGetCatchedRigidBody_MakeSharedPtr();
extern "C" bool InvokeTargetByIdWithFileLine(void* p, const void* a, u32 b, u32 c, W21SpObj sp);
extern "C" void func_002BE210(W21S* self, u32 a, void* b);
extern "C" void func_002BE0C0(W21S* self, void* a, void* b) {
    if (self->unk1B8 == 2) {
        W21SpObj sp = Message_MsgGetCatchedRigidBody_MakeSharedPtr();
        if (InvokeTargetByIdWithFileLine((u8*)a + 0x20, D_007CE3A0, 0x81, self->unk118, sp)) {
            u32 p = sp->unk10;
            if (p != 0) func_002BE210(self, p, b);
        }
    }
}
