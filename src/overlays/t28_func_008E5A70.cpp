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
    u8 pad0[0xA48];
    const char* pA44;
    s32 fA4C;
    u8 padA50[0xBF4 - 0xA50];
    s32 fBF4;
    u8 padBF8[0xC14 - 0xBF8];
    u8 mF74[0xC80 - 0xC14];
    s32 fC80;
};
extern "C" const char* D_00974928[];
extern "C" const char* D_00974938[];
extern "C" const char* D_009749B8[];
extern "C" const char* D_009749C8[];
extern "C" char D_00974940[];
extern "C" s32 func_00681890(const char* a, const char* b);
extern "C" s32 func_002F9560();
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_008D6760_008D7720& a, f32 f);
inline s32 NotListed(const char* name) {
    const char* tab[4] = { D_00974928[0], D_00974938[0], D_009749B8[0], D_009749C8[0] };
    for (int i = 0; i < 4; i++) {
        if (func_00681890(name, tab[i]) == 0) return 0;
    }
    return 1;
}
extern "C" void func_008E5A70(S* s, const char* name) {
    if (s->fBF4 == 0) s->fA4C = (s32)s->pA44;
    if (func_002F9560() && NotListed(name)) {
        s->fC80 = 0;
        s->pA44 = D_00974940;
        func_001620C0(s->mF74, CO_008D6760_008D7720(D_00974940), 0.0f);
    } else {
        s->pA44 = name;
        func_001620C0(s->mF74, CO_008D6760_008D7720(name), 0.0f);
    }
}
