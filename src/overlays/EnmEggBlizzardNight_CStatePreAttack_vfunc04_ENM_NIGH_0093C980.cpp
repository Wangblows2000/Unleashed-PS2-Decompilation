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
struct M40 { f32 m[16]; M40() {} M40(const M40&); };
extern "C" {
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
extern u8 D_009838C8[];
extern void* D_0097E3E8[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_002AF780(void* mgr, s32 a, M40* m, s32 b, s32 c);
u8* func_00164070(void* p);
s32 func_002F9560();
s32 func_002F9570();
CD_008D7720 func_008D6760(void* p);
SpObj func_001620C0(void* p, const CD_008D7720& a, f32 k);
M40 func_00942520(void* o);
void func_001FA090(M40* m, f32 x, f32 y, f32 z);
void func_009431F0(void* o, s32 a, s32 b, s32 c, s32 d, f32 k);
}
inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            func_00539F80(D_00983290, (void*)func_002AF400, D_009838C8);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
extern "C" void EnmEggBlizzardNight_CStatePreAttack_vfunc04_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    *(s32*)(self + 0x5C) = 0;
    *(s32*)(self + 0x60) = 0;
    if (func_002F9560()) {
        CD_008D7720 a = func_008D6760(D_0097E3E8[0]);
        SpObj r = func_001620C0(o + 0xA20, a, 0.0f);
        return;
    }
    if (func_002F9570()) {
        CD_008D7720 a = func_008D6760(D_0097E3E8[0]);
        SpObj r = func_001620C0(o + 0xA20, a, 0.0f);
        return;
    }
    if (*(f32*)(o + 0x9EC) > 0.0f) {
        M40 m = func_00942520(o);
        func_001FA090(&m, 2.0f, 2.0f, 2.0f);
        *(s32*)(o + 0xA1C) = func_002AF780(GetMgr(), 0x6F, &m, 0, 0);
    }
    func_009431F0(o, 0, 1, 0, 0, 0.2f);
    *(s32*)(o + 0xC34) = 0;
}
