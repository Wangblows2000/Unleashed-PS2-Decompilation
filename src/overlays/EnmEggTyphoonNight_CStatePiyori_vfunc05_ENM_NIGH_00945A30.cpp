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
struct CO_008D6760_008D7720 { u32 unk0, unk4, unk8; CO_008D6760_008D7720(u32 a); ~CO_008D6760_008D7720(); };
extern "C" void func_001F9760(void* d, const void* s);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" {
extern f32 D_0087006C;
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_00983970[];
extern const u32 D_0097EF90[];
extern const u32 D_0097EF78[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF860(void* m, s32 id);
void func_002AFC50(void* m, s32 id);
u8* func_00164070(void* p);
f32* func_00164090(void* p);
s32 func_00405E90(f32 k, CVector_ENM_NIGH v);
s32 func_00278A50(void* o);
s32 func_009416A0(void* o);
UnkSharedPtr func_001620C0(void* p, const CO_008D6760_008D7720& a, f32 f);
void func_009431F0(void* o, s32 a, s32 b, s32 c, s32 d, f32 k);
}
inline f32 GetDt(void* s) { return *func_00164090(s); }
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_00983970);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void EnmEggTyphoonNight_CStatePiyori_vfunc05_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    if (func_00405E90(-10.0f, *(CVector_ENM_NIGH*)(o + 0x520))) {
        if (*(s32*)(o + 0xAD0) == 0) {
            if (func_00278A50(o)) {
                CO_008D6760_008D7720 a(D_0097EF90[0]);
                UnkSharedPtr r = func_001620C0(o + 0xA20, a, 0.0f);
                return;
            }
        }
    }
    s32 st = *(s32*)(self + 0x60);
    if (st == 0) {
        f32 v = *(f32*)(self + 0x5C) + D_0087006C * GetDt(self);
        *(f32*)(self + 0x5C) = v;
        if (v > 5.0f) {
            if (func_002AF860(GetMgr(), *(s32*)(o + 0xB94))) {
                func_002AFC50(GetMgr(), *(s32*)(o + 0xB94));
            }
            func_009431F0(o, 0xD, 0, 0, 0, 0.2f);
            *(s32*)(self + 0x60) = 1;
        }
    } else if (st == 1) {
        if (func_009416A0(o)) {
            CO_008D6760_008D7720 a(D_0097EF78[0]);
            UnkSharedPtr r = func_001620C0(o + 0xA20, a, 0.0f);
        }
    }
}
