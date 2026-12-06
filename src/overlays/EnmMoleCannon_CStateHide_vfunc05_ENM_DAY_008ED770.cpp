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
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_DAY() {}
};
struct Q4 {
    f32 x, y, z, w;
    Q4(const Q4& o) : x(o.x), y(o.y), z(o.z), w(o.w) {}
};
struct M4 { u8 b[0x40]; };
struct Tune {
    u8 pad0[0x2C];
    f32 unk2C, unk30, unk34, unk38, unk3C, unk40;
};
class UnkVirt_008ED770 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual s32 v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual f32 v32(); virtual void v33();
    u8 pad20[0xD0 - 0x20];
    void* unkD0;
    u8 padD4[0x530 - 0xD4];
    Q4 unk530;
    u8 pad540[0x9E4 - 0x540];
    u8 unk9E4[0xA3C - 0x9E4];
    Tune* unkA3C;
    u8 padA40[0xA4C - 0xA40];
    s32 unkA4C;
    u8 padA50[4];
    s32 unkA54;
};
extern "C" UnkVirt_008ED770* func_00164070(void* s);
extern "C" u32 D_0093ED88[];
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_008D2510_008D3660& a, f32 f);
extern "C" CVector_ENM_DAY func_00214E20(void* p);
extern "C" M4 func_001FA1B0(const Q4& q);
extern "C" CVector_ENM_DAY func_008D5DE0(const M4& m, const CVector_ENM_DAY& v);
extern "C" CVector_ENM_DAY func_008CF260(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" void func_001F92F0(CVector_ENM_DAY* a, const CVector_ENM_DAY* b);
extern "C" void func_00214F30(void* p, const CVector_ENM_DAY* v);
extern "C" void EnmMoleCannon_CStateHide_vfunc05_ENM_DAY(u8* self) {
    UnkVirt_008ED770* o = func_00164070(self);
    if (o->v28()) {
        func_001620C0(o->unk9E4, CO_008D2510_008D3660(D_0093ED88[0]), 0.0f);
        if (o->unkA54) {
            return;
        }
        o->unkA4C = 0;
        return;
    }
    f32 a = o->v32();
    o->v33();
    if (a <= o->unkA3C->unk30 && a >= o->unkA3C->unk2C) {
        Q4 q = o->unk530;
        CVector_ENM_DAY p = func_00214E20(o->unkD0);
        CVector_ENM_DAY d(0.0f, o->unkA3C->unk34, 0.0f);
        func_008CF260(d, func_008D5DE0(func_001FA1B0(q), d));
        func_001F92F0(&p, &d);
        func_00214F30(o->unkD0, &p);
    } else if (a <= o->unkA3C->unk3C && a >= o->unkA3C->unk38) {
        Q4 q = o->unk530;
        CVector_ENM_DAY p = func_00214E20(o->unkD0);
        CVector_ENM_DAY d(0.0f, o->unkA3C->unk40, 0.0f);
        func_008CF260(d, func_008D5DE0(func_001FA1B0(q), d));
        func_001F92F0(&p, &d);
        func_00214F30(o->unkD0, &p);
    }
}
