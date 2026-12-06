#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001FA490(void* d, const void* s);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_DAY() {}
};
struct M92E080 {
    f32 m[16];
    M92E080() {}
    M92E080(const M92E080& o) { func_001FA490(this, &o); }
};
struct Q92E080 { f32 x, y, z, w; Q92E080() {} };
extern "C" void func_008D2510(void* t, void* s);
extern "C" void func_008D3660(void* t, s32 f);
struct Name92E080 {
    u32 unk0, unk4, unk8;
    Name92E080(void* s) { func_008D2510(this, s); }
    ~Name92E080() { func_008D3660(this, -1); }
};
struct UnkSpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~UnkSpCountedBase();
    virtual void dispose() = 0;
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
struct UnkSharedCount {
    UnkSpCountedBase* pi_;
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
};
class UnkVirt_0092E080 {
public:
    u8 pad0[4];
    u16 unk4;
    u8 pad6[0x1C - 6];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual const M92E080& v24();
    u8 pad20[0xCC - 0x20];
    f32 unkCC;
    u8 padD0[0xA0C - 0xD0];
    u8 unkA0C[0xA6C - 0xA0C];
    s32 unkA6C;
    u8 padA70[0xA8C - 0xA70];
    s32 unkA8C;
    u8 padA90[8];
    s32 unkA98;
    s32 unkA9C;
};
struct G92E080 { u8 pad0[0xD0]; CVector_ENM_DAY unkD0; u8 padDC[0x120 - 0xE0]; M92E080 unk120; };
struct S92E080 {
    u8 pad0[0x5C];
    f32 unk5C;
    f32 unk60;
    s32 unk64;
};
extern "C" {
extern void* D_00873234;
extern s8 D_00873F90;
extern u8 D_00948170[];
extern u8 D_00948B20[];
extern G92E080* D_00872F48;
extern void* const D_009454C8[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002AF780(void* mgr, s32 a, M92E080* m, s32 b, s32 c);
UnkVirt_0092E080* func_00164070(S92E080* s);
f32 func_001640A0(S92E080* s);
f32 func_001EC4E0(f32 v);
void* func_00930110();
CVector_ENM_DAY func_009307F0(void* p, s32 a);
void func_00930720(void* p, s32 a);
s32 func_009307D0(void* p);
s32 func_00930760(void* p, s32 a);
Q92E080 func_001F8B90(const M92E080* m);
M92E080 func_001FA1B0(const Q92E080& q);
CVector_ENM_DAY func_008D5DE0(const M92E080& m, const CVector_ENM_DAY& v);
CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* a, const CVector_ENM_DAY& b);
CVector_ENM_DAY func_001F9D00(const M92E080* m);
void func_001F92E0(CVector_ENM_DAY* v, const CVector_ENM_DAY& b);
CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
Q92E080 func_001F90B0(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b, const CVector_ENM_DAY& c);
void func_00278B40(UnkVirt_0092E080* o, const CVector_ENM_DAY& v);
void func_00278BB0(UnkVirt_0092E080* o, const Q92E080& q);
void func_0092CFF0(UnkVirt_0092E080* o, s32 a);
void func_0092CDD0(UnkVirt_0092E080* o, f32 a, f32 b);
void func_001FA090(M92E080* m, f32 x, f32 y, f32 z);
void func_00278AB0(UnkVirt_0092E080* o);
UnkSharedPtr func_001620C0(void* p, const Name92E080& n, f32 f);
}
inline void* GetMgr() {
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
inline void Effect(UnkVirt_0092E080* o) {
    M92E080 s = o->v24();
    func_001FA090(&s, 0.75f, 0.75f, 0.75f);
    func_002AF780(GetMgr(), 0, &s, 0, 1);
}
extern "C" void EnmEggShackle_CStateShackle_vfunc05_ENM_DAY(S92E080* self) {
    UnkVirt_0092E080* o = func_00164070(self);
    self->unk5C += func_001EC4E0(func_001640A0(self));
    {
        CVector_ENM_DAY v = func_009307F0(func_00930110(), o->unkA6C);
        M92E080 m(D_00872F48->unk120);
        M92E080 r = func_001FA1B0(func_001F8B90(&m));
        func_008CF260(&v, func_008D5DE0(r, v));
        func_001F92E0(&v, func_001F9D00(&m));
        CVector_ENM_DAY d = func_008D0AE0(D_00872F48->unkD0, v);
        Q92E080 q = func_001F90B0(CVector_ENM_DAY(0.0f, 0.0f, 1.0f), d, CVector_ENM_DAY(0.0f, 1.0f, 0.0f));
        func_00278B40(o, v);
        func_00278BB0(o, q);
    }
    if (self->unk5C > 1.0f) {
        { f32 v = self->unk60; v = v + o->unkCC; o->unkCC = v; }
        if (self->unk64 == 0) {
            func_0092CFF0(o, 4);
            self->unk64 = 1;
        }
    }
    if (self->unk5C >= 3.5f) {
        func_0092CDD0(o, 0.1f, 0.3f);
        func_00930720(func_00930110(), o->unkA6C);
        Effect(o);
        func_00278AB0(o);
        o->unk4 |= 1;
    }
    o->unkA8C = func_009307D0(func_00930110());
    switch (func_00930760(func_00930110(), o->unkA6C)) {
    case 1:
        o->unkA98 = 1;
        func_001620C0(o->unkA0C, Name92E080(D_009454C8[0]), 0.0f);
        break;
    case 2:
        o->unkA9C = 1;
        func_001620C0(o->unkA0C, Name92E080(D_009454C8[0]), 0.0f);
        break;
    case 3:
        func_001620C0(o->unkA0C, Name92E080(D_009454C8[0]), 0.0f);
        break;
    }
}
