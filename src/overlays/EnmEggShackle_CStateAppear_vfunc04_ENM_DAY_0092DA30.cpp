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
extern "C" void func_001FA490(void* d, const void* s);
struct M92DA30 {
    f32 m[16];
    M92DA30(const M92DA30& o) { func_001FA490(this, &o); }
};
extern "C" {
extern void* D_00873234;
extern s8 D_00873F90;
extern u8 D_00948170[];
extern u8 D_00948B20[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002AF780(void* mgr, s32 a, M92DA30* m, s32 b, s32 c);
}
inline void* GetMgr2() {
    if (!D_00873234) {
        if (!D_00873F90) {
            func_002AF3C0(D_00948170);
            func_00539F80(D_00948170, (void*)func_002AF400, D_00948B20);
            D_00873F90 = 1;
        }
        D_00873234 = D_00948170;
    }
    return D_00873234;
}
struct S92DA30 { u8 pad[0xC]; f32 unkC; };
class UnkVirt_0092DA30 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25();
    virtual void v26(s32 a, s32 b, s32 c, f32 f);
    u8 pad20[0xCC - 0x20];
    f32 unkCC;
    u8 padD0[0x4D0 - 0xD0];
    M92DA30 unk4D0;
    u8 pad510[0x9D8 - 0x510];
    s32 unk9D8;
    u8 pad9DC[0xA0C - 0x9DC];
    u8 unkA0C[0xAA4 - 0xA0C];
    s32 unkAA4;
    s32 unkAA8;
    u8 padAAC[0xB10 - 0xAAC];
    S92DA30* unkB10;
};
extern "C" u32 D_009454A8[];
extern "C" UnkVirt_0092DA30* func_00164070(void* s);
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_008D2510_008D3660& a, f32 f);
extern "C" void func_0092CFF0(UnkVirt_0092DA30* o, s32 a);
extern "C" void EnmEggShackle_CStateAppear_vfunc04_ENM_DAY(void* self) {
    UnkVirt_0092DA30* o = func_00164070(self);
    s32 st = o->unk9D8;
    if (st == 0) {
        func_001620C0(o->unkA0C, CO_008D2510_008D3660(D_009454A8[0]), 0.0f);
    } else if (st == 1) {
        f32 t = o->unkB10->unkC / 0.5f;
        o->v26(2, 1, 0, 0.2f);
        o->unkCC = t;
    } else if (st == 3) {
        M92DA30 m(o->unk4D0);
        func_002AF780(GetMgr2(), 0x63, &m, 0, 1);
        func_0092CFF0(o, 5);
    }
    o->unkAA8 = 1;
    o->unkAA4 = 0;
}
