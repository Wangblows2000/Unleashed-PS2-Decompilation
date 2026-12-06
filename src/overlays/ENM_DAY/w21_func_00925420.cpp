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
struct W21S {
    u8 pad[0xC94];
    u32 unkC94;
    u8 padC98[0xD10 - 0xC98];
    f32 unkD10;
    f32 unkD14;
    f32 unkD18;
    u8 padD1C[0xD2C - 0xD1C];
    u32 unkD2C;
    u8 padD30[0xD3C - 0xD30];
    u32 unkD3C;
};
extern u8 D_009449D0[];
extern void* D_00872F48;
extern "C" void* func_001ED750(void* a, s32 b, s32 c);
extern "C" W21SpObj Message_MsgEnablePlayerPad_ENM_DAY_MakeSharedPtr_ENM_DAY(const u8& z);
extern "C" void InvokeTargetByIdWithFileLine(void* p, const void* a, u32 b, void* c, W21SpObj sp);
extern "C" void func_00925420(W21S* self) {
    self->unkD2C = 0;
    self->unkC94 = 0;
    self->unkD10 = 1.0f;
    self->unkD14 = 1.0f;
    self->unkD18 = 1.0f;
    self->unkD3C = 0;
    u8 z = 1;
    W21SpObj sp = Message_MsgEnablePlayerPad_ENM_DAY_MakeSharedPtr_ENM_DAY(z);
    InvokeTargetByIdWithFileLine((u8*)self + 0x20, D_009449D0, 0x575, func_001ED750(D_00872F48, 0, 0), sp);
}
