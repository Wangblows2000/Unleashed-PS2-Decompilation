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
struct SpObj { void* px; UnkSharedCount pn; };
class CD_008D7720 { public: CD_008D7720(const CD_008D7720&); ~CD_008D7720(); char pad[0xC]; };
extern "C" void func_001F9760(void* out, const void* in);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const void* in) { func_001F9760(this, in); }
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" {
extern void* D_0097EF78[];
extern void* D_0097EF90[];
extern void* D_0097EFF0[];
u8* func_00164070(void* p);
s32 func_00405E90(const CVector_ENM_NIGH& v, f32 k);
s32 func_00278A50(void* p);
s32 func_002F9560();
s32 func_002F9570();
f32 func_001640A0(void* p);
f32 func_001EC4E0(f32 f);
s32 func_00278880(void* p, f32 f);
s32 func_009428D0(void* p, f32 f);
void func_00941C30(void* p);
CD_008D7720 func_008D6760(void* p);
SpObj func_001620C0(void* p, const CD_008D7720& a, f32 k);
}
extern "C" void EnmEggTyphoonNight_CStateTurn_vfunc05_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    if (func_00405E90(CVector_ENM_NIGH(o + 0x520), -10.0f) && *(s32*)(o + 0xAD0) == 0 && func_00278A50(o)) {
        CD_008D7720 a = func_008D6760(D_0097EF90[0]);
        SpObj r = func_001620C0(o + 0xA20, a, 0.0f);
    } else if (func_002F9560()) {
        CD_008D7720 a = func_008D6760(D_0097EF78[0]);
        SpObj r = func_001620C0(o + 0xA20, a, 0.0f);
    } else {
        *(f32*)(self + 0x5C) += func_001EC4E0(func_001640A0(self));
        if (func_00278880(o, *(f32*)(o + 0x9D4))) {
            if (func_009428D0(o, *(f32*)(o + 0x9E0))) {
                if (*(f32*)(o + 0xA7C) > 0.0f || func_002F9570()) {
                    CD_008D7720 a = func_008D6760(D_0097EF78[0]);
                    SpObj r = func_001620C0(o + 0xA20, a, 0.0f);
                } else {
                    CD_008D7720 a = func_008D6760(D_0097EFF0[0]);
                    SpObj r = func_001620C0(o + 0xA20, a, 0.0f);
                }
            } else {
                func_00941C30(o);
            }
        } else {
            CD_008D7720 a = func_008D6760(D_0097EF78[0]);
            SpObj r = func_001620C0(o + 0xA20, a, 0.0f);
        }
    }
}
