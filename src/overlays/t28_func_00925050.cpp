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
class CO_008D6760_008D7720 {
public:
    u32 a, b, c;
    CO_008D6760_008D7720(const char*);
    ~CO_008D6760_008D7720();
};
struct S {
    u8 pad0[0xA44];
    const char* pA44;
    u8 padA48[0xD34 - 0xA48];
    s32 fD34;
    u8 padD38[0xD84 - 0xD38];
    s32 fD84;
    u8 padD88[0xDA0 - 0xD88];
    s32 fDA0;
    u8 padDA4[0xF74 - 0xDA4];
    u8 mF74[4];
};
extern "C" char D_0097ADB8[];
extern "C" char D_0097ADC0[];
extern "C" char D_0097ADE8[];
extern "C" char D_0097ADF8[];
extern "C" char D_0097AE78[];
extern "C" char D_0097AE00[];
extern "C" char D_0097AE08[];
extern "C" char D_0097AE18[];
extern "C" char D_0097AE20[];
extern "C" char D_0097ADD0[];
extern "C" s32 func_00681890(const char* a, const char* b);
extern "C" s32 func_002F9560();
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_008D6760_008D7720& a, f32 f);
inline s32 NotListed(const char* name) {
    const char* tab[9] = { D_0097ADB8, D_0097ADC0, D_0097ADE8, D_0097ADF8, D_0097AE78, D_0097AE00, D_0097AE08, D_0097AE18, D_0097AE20 };
    for (int i = 0; i < 9; i++) {
        if (func_00681890(name, tab[i]) == 0) return 0;
    }
    return 1;
}
extern "C" void func_00925050(S* s, const char* name) {
    if (func_00681890(name, D_0097AE18) == 0 && s->fD84) {
        s->fDA0 = 1;
        s->fD34 = 0;
        return;
    }
    if (func_002F9560() && NotListed(name)) {
        s->pA44 = D_0097ADD0;
        func_001620C0(s->mF74, CO_008D6760_008D7720(D_0097ADD0), 0.0f);
    } else {
        s->pA44 = name;
        func_001620C0(s->mF74, CO_008D6760_008D7720(name), 0.0f);
    }
}
