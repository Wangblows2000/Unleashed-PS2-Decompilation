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
struct W21S { u8 pad[0x1AF]; u8 unk1AF; };
struct W21G { u8 pad[0x17C]; u32 unk17C; };
extern W21G* D_00872F48;
extern u8 D_0082EAE0[];
extern "C" W21SpObj Message_MsgSetPosSlidingQTE_MakeSharedPtr(const f32& a, const f32& b);
extern "C" void InvokeTargetByIdWithFileLine(void* p, const void* a, u32 b, u32 c, W21SpObj sp);
extern "C" void SendMsgSetPosSlidingQTE(W21S* self, f32 a, f32 b) {
    u32 g = D_00872F48->unk17C;
    if (g != 0 && self->unk1AF != 0) {
        W21SpObj sp = Message_MsgSetPosSlidingQTE_MakeSharedPtr(a, b);
        InvokeTargetByIdWithFileLine((u8*)self + 0x20, D_0082EAE0, 0xD0, g, sp);
    }
}
/* SendMsgSetPosSlidingQTE was func_006920F0 (address 0x006920F0); evidence: analysis/naming/names.csv */
