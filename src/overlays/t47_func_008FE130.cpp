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
class UnkVirt_008FE130 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual s32 v28();
};
extern "C" u32 D_0093FAB8[];
extern "C" u32 D_0093FA88[];
extern "C" u32 D_0093FAA8[];
extern "C" u32 D_0093FA38[];
extern "C" UnkVirt_008FE130* func_00164070(void* p);
extern "C" s32 func_008F24D0(void* p);
extern "C" s32 func_008F2350(void* p);
extern "C" s32 func_008F2160(void* p, void* q, f32 f);
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_008D2510_008D3660& a, f32 f);
extern "C" void EnmEggFighterShield_CStateAttackEndWait_vfunc05_ENM_DAY(void* arg) {
    UnkVirt_008FE130* o = func_00164070(arg);
    u8* p = (u8*)o;
    if (o->v28()) {
        if (func_008F24D0(p)) {
            func_001620C0(p + 0xC38, CO_008D2510_008D3660(D_0093FAB8[0]), 0.0f);
        } else if (func_008F2350(p)) {
            func_001620C0(p + 0xC38, CO_008D2510_008D3660(D_0093FA88[0]), 0.0f);
        } else if (func_008F2160(p, p + 0xAF0, *(f32*)(p + 0xA00))) {
            *(s32*)(p + 0xB84) = 1;
            func_001620C0(p + 0xC38, CO_008D2510_008D3660(D_0093FAA8[0]), 0.0f);
        } else {
            func_001620C0(p + 0xC38, CO_008D2510_008D3660(D_0093FA38[0]), 0.0f);
        }
    }
}
