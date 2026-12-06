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
struct CO_000DCC90_000D2760 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CO_000DCC90_000D2760(u32 a);
    ~CO_000DCC90_000D2760();
};
struct C_0084A2C0 {
    f32 x, y, z;
    virtual ~C_0084A2C0() {}
};
struct E { char pad[0x114]; void* unk114; };
struct Self { char pad[0x84]; s32 unk84; };
extern u32 D_00872798;
extern u32 D_00872794;
extern f32 D_00873988;
extern f32 D_008700B0;
extern "C" E* func_00164070(void* s);
extern "C" s32 func_00182E50(E* e);
extern "C" s32 func_00167510(void* a, s32* b, f32* c, s32 d);
extern "C" f32 func_00167660(s32 a);
extern "C" f32 func_00164080(void* s);
extern "C" UnkSharedPtr func_00163F10(void* p, const CO_000DCC90_000D2760& a, f32 f);
extern "C" C_0084A2C0 func_00183250(E* e);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0& v, f32 f);
extern "C" void func_001832D0(E* e, const C_0084A2C0& v);
extern "C" void CSonicStateHomingAttackDG_vfunc05(Self* self) {
    E* e = func_00164070(self);
    if (func_00182E50(e)) {
        func_00163F10(self, CO_000DCC90_000D2760(D_00872798), 0.0f);
    } else if (self->unk84 == 0) {
        s32 a;
        f32 b;
        f32 f;
        if (func_00167510(e->unk114, &a, &b, 0xD6)) {
            f = b * func_00167660(a);
        } else {
            f = D_00873988;
        }
        if (func_00164080(self) > f) {
            func_00163F10(self, CO_000DCC90_000D2760(D_00872794), 0.0f);
            func_001832D0(e, func_0016F6D0(func_00183250(e), D_008700B0));
        }
    }
}
/* CSonicStateHomingAttackDG_vfunc05 was func_004DAE90 (address 0x004DAE90); evidence: analysis/naming/names.csv */
