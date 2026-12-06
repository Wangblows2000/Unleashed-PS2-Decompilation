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
struct CVector_ENM_DAY {
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
struct W21S {
    u8 pad[0x9DC];
    f32 unk9DC;
    f32 unk9E0;
    u8 pad9E4[0x9EC - 0x9E4];
    f32 unk9EC;
    u8 pad9F0[0xA1C - 0x9F0];
    s32 unkA1C;
};
extern u8 D_0093CCD0[];
extern void* D_00872F48;
extern "C" void func_001F94C0(CVector_ENM_DAY* p);
extern "C" void* func_001ED750(void* a, s32 b, s32 c);
extern "C" W21SpObj Message_MsgGetPosition_ENM_DAY_MakeSharedPtr_ENM_DAY(CVector_ENM_DAY* v);
extern "C" void InvokeTargetByIdWithFileLine(void* p, const void* a, u32 b, void* c, W21SpObj sp);
extern "C" s32 func_008D54F0(void* self, CVector_ENM_DAY* v, f32 a, f32 b, f32 c);
extern "C" void func_008D5810(W21S* self) {
    CVector_ENM_DAY v;
    func_001F94C0(&v);
    {
        W21SpObj sp = Message_MsgGetPosition_ENM_DAY_MakeSharedPtr_ENM_DAY(&v);
        InvokeTargetByIdWithFileLine((u8*)self + 0x20, D_0093CCD0, 0x13F, func_001ED750(D_00872F48, 0, 0), sp);
    }
    self->unkA1C = func_008D54F0(self, &v, self->unk9EC, self->unk9DC, self->unk9E0);
}
