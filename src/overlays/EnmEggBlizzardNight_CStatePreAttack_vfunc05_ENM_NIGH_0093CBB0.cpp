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
class UnkVirt_0093CBB0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38();
    virtual void v39(f32 k);
};
extern "C" {
extern const u32 D_0097E400[];
extern const u32 D_0097E3E8[];
extern const u32 D_0097E470[];
u8* func_00164070(void* p);
f32 func_001640A0(void* p);
f32 func_001EC4E0(f32 k);
s32 func_00405E90(f32 k, CVector_ENM_NIGH v);
s32 func_00278A50(void* o);
s32 func_002F9560();
s32 func_002F9570();
void func_00942030(void* o, f32 k);
s32 func_009416A0(void* o);
void func_00942260(void* o);
UnkSharedPtr func_001620C0(void* p, const CO_008D6760_008D7720& a, f32 f);
void func_009431F0(void* o, s32 a, s32 b, s32 c, s32 d, f32 k);
void func_00943280(void* o, s32 a, s32 b, s32 c);
}
extern "C" void EnmEggBlizzardNight_CStatePreAttack_vfunc05_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    if (func_00405E90(-10.0f, *(CVector_ENM_NIGH*)(o + 0x520))) {
        if (*(s32*)(o + 0xAD0) == 0) {
            if (func_00278A50(o)) {
                CO_008D6760_008D7720 a(D_0097E400[0]);
                UnkSharedPtr r = func_001620C0(o + 0xA20, a, 0.0f);
                return;
            }
        }
    }
    if (func_002F9560()) {
        CO_008D6760_008D7720 a(D_0097E3E8[0]);
        UnkSharedPtr r = func_001620C0(o + 0xA20, a, 0.0f);
        return;
    }
    if (func_002F9570()) {
        CO_008D6760_008D7720 a(D_0097E3E8[0]);
        UnkSharedPtr r = func_001620C0(o + 0xA20, a, 0.0f);
        return;
    }
    func_00942030(o, 2.0f);
    switch (*(s32*)(self + 0x60)) {
    case 0:
        if (*(f32*)(self + 0x5C) <= *(f32*)(o + 0x9EC)) {
            *(f32*)(self + 0x5C) = *(f32*)(self + 0x5C) + func_001EC4E0(func_001640A0(self));
        } else {
            func_009431F0(o, 0x11, 0, 0, 0, 0.2f);
            func_00943280(o, 0x13EAE, 0, -1);
            *(s32*)(self + 0x60) = 1;
        }
        break;
    case 1:
        if (func_009416A0(o)) {
            func_00942260(o);
            ((UnkVirt_0093CBB0*)o)->v39(25.0f);
            CO_008D6760_008D7720 a(D_0097E470[0]);
            UnkSharedPtr r = func_001620C0(o + 0xA20, a, 0.0f);
        }
        break;
    }
}
