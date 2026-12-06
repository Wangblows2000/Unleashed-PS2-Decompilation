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
    CVector() {}
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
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
    virtual void unk_v36(s32 a);
};
extern "C" f32 fabsf(f32);
extern f32 D_0087028C;
extern f32 D_008B40A0[];
extern u32 D_008731D0;
extern "C" char D_0082FCA8[];
struct W21S { u8 unk0[0xA0]; u8 unkA0[0x18]; f32 unkB8; };
extern "C" W21E* func_00164070();
extern "C" void func_00185AB0(void* e, f32 f);
extern "C" void func_001856E0(void* e, s32 a);
extern "C" void func_001856D0(void* e, s32 a);
extern "C" void func_00183660(void* e);
extern "C" CVector func_00188FA0(void* e);
extern "C" CVector func_000DB420(void* a, const CVector& b);
extern "C" void func_00189070(void* e, const CVector& v);
extern "C" f32 func_00207090(W21S* s);
extern "C" CVector CPlayerSpeedStateReactionAttack_CalcVelocityToTarget(W21S* s, f32 f);
extern "C" void func_001832D0(void* e, const CVector& v);
extern "C" void func_00188860(void* e, f32* p);
extern "C" void Vec3_Normalize(CVector& v);
extern "C" void func_001859B0(void* e, const CVector& v);
extern "C" void func_00188DC0(void* e, u32 a);
extern "C" void func_002D62C0(void* p, s32 a);
extern "C" void func_0016E2C0(void* e, s32 a);
extern "C" void CPlayerSpeedStateReactionAttack_vfunc04(W21S* self) {
    W21E* e = func_00164070();
    func_00185AB0(e, -1.0f);
    func_001856E0(e, 0x1A);
    func_001856E0(e, 1);
    func_001856E0(e, 1);
    func_001856D0(e, 4);
    func_00183660(e);
    func_000DB420(self->unkA0, func_00188FA0(e));
    { CVector zz(0.0f, 0.0f, 0.0f); func_00189070(e, zz); }
    self->unkB8 = func_00207090(self);
    CVector v = CPlayerSpeedStateReactionAttack_CalcVelocityToTarget(self, self->unkB8);
    func_001832D0(e, v);
    f32 z = 0.0f; if (!(D_008B40A0[0] == z && D_008B40A0[1] == z && D_008B40A0[2] == z)) func_00188860(e, D_008B40A0);
    Vec3_Normalize(v);
    if (fabsf(v.y) < D_0087028C) func_001859B0(e, v);
    e->unk_v35(CO_000DCC90_000D2760(D_0082FCA8));
    func_00188DC0(e, D_008731D0);
    func_002D62C0((char*)e + 0x3FC, 0x10);
    func_0016E2C0(e, 2);
    e->unk_v36(3);
    e->unk_v36(4);
}
/* CPlayerSpeedStateReactionAttack_vfunc04 was func_00694320 (address 0x00694320); evidence: analysis/naming/names.csv */
