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
struct CO_000DCC90_000D2760 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CO_000DCC90_000D2760(u32 a);
    CO_000DCC90_000D2760(const void* a);
    ~CO_000DCC90_000D2760();
};
struct CVector {
    f32 x, y, z;
    virtual ~CVector() {}
};
struct W21E {
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
    virtual void unk_v4();
    virtual void unk_v5();
    virtual void unk_v6();
    virtual void unk_v7();
    virtual void unk_v8();
    virtual void unk_v9();
    virtual void unk_v10();
    virtual void unk_v11();
    virtual void unk_v12();
    virtual void unk_v13();
    virtual void unk_v14();
    virtual void unk_v15();
    virtual void unk_v16();
    virtual void unk_v17();
    virtual void unk_v18();
    virtual void unk_v19();
    virtual void unk_v20();
    virtual void unk_v21();
    virtual void unk_v22();
    virtual void unk_v23();
    virtual void unk_v24();
    virtual void unk_v25();
    virtual void unk_v26();
    virtual void unk_v27();
    virtual void unk_v28();
    virtual void unk_v29();
    virtual void unk_v30();
    virtual void unk_v31();
    virtual void unk_v32();
    virtual void unk_v33();
    virtual void unk_v34();
    virtual void unk_v35(const CO_000DCC90_000D2760& a);
};
extern u32 D_00870F0C;
extern u8 D_007B6F70[];
extern "C" W21E* func_00164070();
extern "C" s32 func_00182E50(void* e);
extern "C" CVector func_001835D0(void* e);
extern "C" CVector func_0016F6D0(f32 f, const CVector& v);
extern "C" void func_00183380(void* e, const CVector& v);
extern "C" void func_0016E2C0(void* e, s32 a);
extern "C" void func_00185AB0(void* e, f32 f);
extern "C" void func_00183660(void* e);
extern "C" void func_001DC470(void* e);
extern "C" UnkSharedPtr func_00163F10(void* p, const CO_000DCC90_000D2760& a, f32 f);
extern "C" void CSonicContext_CStateStumbleAir_Enter(void* self) {
    W21E* e = func_00164070();
    if (func_00182E50(e)) {
        func_00163F10(self, CO_000DCC90_000D2760(D_00870F0C), 0.0f);
    } else {
        {
            CVector v = func_001835D0(e);
            CVector v2 = func_0016F6D0(10.0f, v);
            func_00183380(e, v2);
        }
        func_0016E2C0(e, 0x71);
        func_00185AB0(e, -1.0f);
        func_00183660(e);
        func_001DC470(e);
        e->unk_v35(CO_000DCC90_000D2760(D_007B6F70));
    }
}
/* CSonicContext_CStateStumbleAir_Enter was func_001B4480 (address 0x001B4480); evidence: analysis/naming/names.csv */
