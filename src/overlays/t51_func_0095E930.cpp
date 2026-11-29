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
struct CO_008D6760_008D7720 { u32 unk0, unk4, unk8; CO_008D6760_008D7720(const char* a); ~CO_008D6760_008D7720(); };
extern "C" {
extern char D_00980BD8[];
extern char D_00980BE0[];
extern char D_00980C00[];
extern char D_00980C08[];
extern char D_00980C10[];
extern char D_00980C18[];
extern char D_00980C20[];
extern char D_00980C30[];
extern char D_00980BE8[];
extern char D_00980C38[];
s32 func_002F9560();
s32 func_002F9570();
s32 func_00681890(const char* a, const char* b);
UnkSharedPtr func_001620C0(void* p, const CO_008D6760_008D7720& a, f32 f);
}
inline s32 Check(const char* n) {
    const char* t[7] = { D_00980BD8, D_00980BE0, D_00980C00, D_00980C08, D_00980C10, D_00980C18, D_00980C20 };
    for (int i = 0; i < 7; i++) {
        if (!func_00681890(n, t[i])) return 0;
    }
    return 1;
}
extern "C" void func_0095E930(u8* self, const char* name) {
    if (name == D_00980C30) {
        *(const char**)(self + 0xA1C) = *(const char**)(self + 0xA18);
    }
    if (func_002F9560() && Check(name)) {
        *(const char**)(self + 0xA18) = D_00980BE8;
        CO_008D6760_008D7720 a(D_00980BE8);
        UnkSharedPtr r = func_001620C0(self + 0xC3C, a, 0.0f);
        return;
    }
    if (func_002F9570() && Check(name)) {
        *(const char**)(self + 0xA18) = D_00980C38;
        CO_008D6760_008D7720 a(D_00980C38);
        UnkSharedPtr r = func_001620C0(self + 0xC3C, a, 0.0f);
        return;
    }
    *(const char**)(self + 0xA18) = name;
    CO_008D6760_008D7720 a(name);
    UnkSharedPtr r = func_001620C0(self + 0xC3C, a, 0.0f);
}
