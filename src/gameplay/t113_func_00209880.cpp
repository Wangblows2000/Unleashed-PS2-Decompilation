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
    CO_000DCC90_000D2760(const void* a);
    ~CO_000DCC90_000D2760();
};
struct boost_any_placeholder {
    virtual ~boost_any_placeholder() {}
};
struct boost_any_holder_bool : boost_any_placeholder {
    u8 unk4;
    boost_any_holder_bool(const u8& v) : unk4(v) {}
    virtual ~boost_any_holder_bool() {}
};
struct Slot {
    u8 unk0[0xC];
    boost_any_placeholder* unkC;
};
extern u32 D_008712BC;
extern u32 D_008712B8;
extern f32 D_00873054;
extern u8 D_007C4728[];
extern "C" u8* func_00164070(void* self);
extern "C" void func_0020A3C0(void* self);
extern "C" s32 func_00182E50(void* e);
extern "C" s32 func_0016E260(void* e);
extern "C" Slot* func_001761D0(void* p, const CO_000DCC90_000D2760& a);
extern "C" s32 func_00167510(u32 a, u32* out, f32* scale, s32 id);
extern "C" f32 func_00167660(u32 a);
extern "C" f32 func_00164080(void* self);
extern "C" UnkSharedPtr func_00163F10(void* p, const CO_000DCC90_000D2760& a, f32 f);
struct Z {};
static inline f32 get_limit(u8* e, s32 id, Z) {
    u32 h;
    f32 scale;
    if (func_00167510(*(u32*)(e + 0x114), &h, &scale, id)) {
        return scale * func_00167660(h);
    }
    return D_00873054;
}
extern "C" void func_00209880(u8* self) {
    u8* e = func_00164070(self);
    func_0020A3C0(self);
    if (func_00182E50(e)) {
        if (func_0016E260(e)) {
            {
                CO_000DCC90_000D2760 tmp(D_007C4728);
                boost_any_placeholder** p = &func_001761D0(self + 0x28, tmp)->unkC;
                boost_any_placeholder* n = new boost_any_holder_bool(self[0x78]);
                boost_any_placeholder* old = *p;
                *p = n;
                delete old;
            }
            func_00163F10(self, CO_000DCC90_000D2760(D_008712BC), 0.0f);
        }
    } else {
        if (func_00164080(self) > get_limit(e, 0x2F, Z())) {
            func_00163F10(self, CO_000DCC90_000D2760(D_008712B8), 0.0f);
        }
    }
}
