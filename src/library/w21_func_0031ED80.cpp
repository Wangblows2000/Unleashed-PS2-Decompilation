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
struct W21Obj { u8 pad[0x14]; u32 unk14; u32 unk18; };
struct W21SpObj { W21Obj* px; UnkSharedCount pn; W21Obj* operator->() const { return px; } };
struct W21S { u8 pad[0x154]; u32 unk154; };
struct W21B { u8 pad[0x5F0]; u32 unk5F0; u32 unk5F4; };
extern u8 D_007D3730[];
extern "C" W21SpObj Message_MsgSetCatchingInfo_MakeSharedPtr(void* a);
extern "C" void func_001FA490(void* p, void* a);
extern "C" void InvokeTargetByIdWithFileLine(void* p, const void* a, u32 b, u32 c, W21SpObj sp);
extern "C" void GimPyramidCatch_SendMsgSetCatchingInfo(W21S* self, W21B* b, void* c) {
    W21SpObj sp = Message_MsgSetCatchingInfo_MakeSharedPtr(c);
    sp->unk14 = b->unk5F0;
    sp->unk18 = b->unk5F4;
    InvokeTargetByIdWithFileLine((u8*)b + 0x20, D_007D3730, 0x236, self->unk154, sp);
    func_001FA490((u8*)self + 0x170, c);
}
/* GimPyramidCatch_SendMsgSetCatchingInfo was func_0031ED80 (address 0x0031ED80); evidence: analysis/naming/names.csv */
