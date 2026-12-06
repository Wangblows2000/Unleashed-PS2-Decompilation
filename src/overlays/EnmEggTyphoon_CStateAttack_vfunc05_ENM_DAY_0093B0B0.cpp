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
struct CO_008D2510_008D3660 { u32 unk0, unk4, unk8; CO_008D2510_008D3660(u32 a); ~CO_008D2510_008D3660(); };
class UnkVirt_0093B0B0 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(f32 f);
};
extern "C" UnkVirt_0093B0B0* func_00164070(void* s);
extern "C" f32 func_001640A0(void* s);
extern "C" f32 func_001EC4E0(f32 f);
extern "C" void func_008D1F40(void* o, void* p, s32 a, s32 b);
extern "C" void func_008D1190(void* o);
extern "C" s32 func_00278880(void* o, f32 f);
extern "C" s32 func_008D1410(void* o, f32 f);
extern "C" void func_008D0DB0(void* o, f32 f);
extern "C" u32 D_00946D68[];
extern "C" u32 D_00946D18[];
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_008D2510_008D3660& a, f32 f);
extern "C" void EnmEggTyphoon_CStateAttack_vfunc05_ENM_DAY(u8* self) {
    UnkVirt_0093B0B0* o = func_00164070(self);
    u8* p = (u8*)o;
    o->v48(*(f32*)(self + 0x5C) += func_001EC4E0(func_001640A0(self)));
    func_008D1F40(o, p + 0xAA8, 1, 0);
    if (*(s32*)(p + 0x9F0) == 0) {
        if (*(f32*)(self + 0x5C) < *(f32*)(p + 0x9C8)) return;
        func_008D1190(o);
        if (func_00278880(o, *(f32*)(p + 0x9D4)) && func_008D1410(o, *(f32*)(p + 0x9E0))) {
            func_001620C0(p + 0xA04, CO_008D2510_008D3660(D_00946D68[0]), 0.0f);
        } else {
            func_001620C0(p + 0xA04, CO_008D2510_008D3660(D_00946D18[0]), 0.0f);
        }
    } else {
        func_008D0DB0(o, *(s32*)(p + 0x9F0) == 1 ? *(f32*)(p + 0x9F4) : -*(f32*)(p + 0x9F4));
    }
}
