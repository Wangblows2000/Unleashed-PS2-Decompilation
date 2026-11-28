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
struct CO_00990B00_00991A50 { u32 unk0, unk4, unk8; CO_00990B00_00991A50(void* a); ~CO_00990B00_00991A50(); };
struct W21S {
    u8 unk0[0xA08];
    s32 unkA08;
    u8 padA0C[0xA58 - 0xA0C];
    f32 unkA58;
    u8 padA5C[0xA88 - 0xA5C];
    u8 unkA88[16];
    u8 padA98[0xBE8 - 0xA98];
    s32 unkBE8;
    u8 padBEC[0xC80 - 0xBEC];
    s32 unkC80;
    u8 padC84[0xCF0 - 0xC84];
    s32 unkCF0;
    s32 unkCF4;
    u8 padCF8[0xCFC - 0xCF8];
    s32 unkCFC;
    f32 unkD00;
    u8 padD04[0xDB8 - 0xD04];
    s32 unkDB8;
    s32 unkDBC;
    f32 unkDC0;
};
extern u32 D_009A3A70[];
extern "C" f32 func_0098D430(W21S* s);
extern "C" s32 func_00680488();
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_00990B00_00991A50& a, f32 f);
extern "C" void func_00987A10(W21S* s) {
    if (!(s->unkDC0 < func_0098D430(s))) {
        s->unkCF0 = 3;
    } else {
        if (s->unkA08 == 1) {
            if (s->unkC80 == 1) {
                s->unkCF0 = 2;
            } else {
                s->unkCF0 = func_00680488() % 3;
                if (s->unkCF0 == s->unkCF4) {
                    s->unkCF0 = (s->unkCF4 + 1) % 3;
                }
            }
            s->unkCF4 = s->unkCF0;
        } else {
            s->unkCF0 = 1;
            s->unkCF4 = 1;
        }
    }
    s->unkDB8 = 0;
    s->unkDBC = 0;
    s->unkBE8 = 0;
    s->unkCFC = 0;
    s->unkA58 = 4.0f;
    s->unkD00 = 0.125f;
    func_001620C0(s->unkA88, CO_00990B00_00991A50(D_009A3A70), 0.0f);
}
