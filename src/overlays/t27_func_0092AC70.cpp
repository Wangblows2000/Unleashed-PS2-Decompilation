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
extern "C" char D_0097BB28[];
extern "C" char D_0097BB30[];
extern "C" char D_0097BB60[];
extern "C" char D_0097BB70[];
extern "C" char D_0097BB58[];
extern "C" char D_0097BB78[];
extern "C" char D_0097BB80[];
extern "C" char D_0097BB90[];
extern "C" char D_0097BB98[];
extern "C" char D_0097BB40[];
extern "C" s32 func_002F9560();
extern "C" s32 func_00681890(const char* a, const char* b);
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_008D6760_008D7720& a, f32 f);
static inline s32 notIn(const char* n) {
    const char* tab[9] = { D_0097BB28, D_0097BB30, D_0097BB60, D_0097BB70, D_0097BB58, D_0097BB78, D_0097BB80, D_0097BB90, D_0097BB98 };
    for (int i = 0; i < 9; i++) {
        if (func_00681890(n, tab[i]) == 0) return 0;
    }
    return 1;
}
extern "C" void func_0092AC70(u8* self, const char* n) {
    if (func_002F9560() && notIn(n)) {
        *(const char**)(self + 0xA44) = D_0097BB40;
        func_001620C0(self + 0xF74, CO_008D6760_008D7720(D_0097BB40), 0.0f);
    } else {
        *(const char**)(self + 0xA44) = n;
        func_001620C0(self + 0xF74, CO_008D6760_008D7720(n), 0.0f);
    }
}
