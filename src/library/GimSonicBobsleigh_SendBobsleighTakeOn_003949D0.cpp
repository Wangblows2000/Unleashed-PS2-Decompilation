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
struct W21S { u8 pad[0x1B4]; void* unk1B4; u8 pad2[0x1F8 - 0x1B8]; u8 unk1F8; u8 unk1F9; };
struct W21G { u8 pad[4]; };
extern W21G* D_00872F48;
extern u8 D_007EF430[];
extern "C" bool func_001F8160(void* a);
extern "C" void* func_001ED750(void* a, s32 b, s32 c);
extern "C" W21SpObj Message_MsgBobsleighTakeOn_MakeSharedPtr(void* a);
extern "C" void InvokeTargetByIdWithFileLine(void* p, const void* a, u32 b, void* c, W21SpObj sp);
extern "C" void GimSonicBobsleigh_SendBobsleighTakeOn(W21S* self) {
    if (self->unk1B4 != 0 && func_001F8160(self->unk1B4)) {
        void* o = func_001ED750(D_00872F48, 0, 0);
        {
            W21SpObj sp = Message_MsgBobsleighTakeOn_MakeSharedPtr((u8*)self + 0xC0);
            InvokeTargetByIdWithFileLine((u8*)self + 0x20, D_007EF430, 0x15C, o, sp);
        }
        self->unk1F8 = 1;
        self->unk1F9 = 0;
    } else {
        self->unk1F8 = 0;
        self->unk1F9 = 0;
    }
}
/* GimSonicBobsleigh_SendBobsleighTakeOn was func_003949D0 (address 0x003949D0); evidence: analysis/naming/names.csv */
