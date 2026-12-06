#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(const CVector_ENM_DAY& o);
    CVector_ENM_DAY(const CVector_ENM_DAY* in);
    virtual ~CVector_ENM_DAY() {}
};
extern "C" void func_001F9760(CVector_ENM_DAY* out, const CVector_ENM_DAY* in);
inline CVector_ENM_DAY::CVector_ENM_DAY(const CVector_ENM_DAY& o) {
    func_001F9760(this, &o);
}
inline CVector_ENM_DAY::CVector_ENM_DAY(const CVector_ENM_DAY* in) {
    func_001F9760(this, in);
}
class UnkVirt_00934B70 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual void v26(s32 a, s32 b, s32 c, f32 t);
    u8 pad20[0x520 - 0x20];
    CVector_ENM_DAY unk520;
    u8 pad530[0x548 - 0x530];
    s32 unk548;
    u8 pad54C[0xA90 - 0x54C];
    s32 unkA90;
    u8 padA94[0xAA0 - 0xA94];
    CVector_ENM_DAY unkAA0;
};
struct S934B70 {
    u8 pad0[0x60];
    CVector_ENM_DAY unk60;
    f32 unk70;
    u8 pad74[4];
    f32 unk78;
    u8 pad7C[4];
    s32 unk80;
    u8 pad84[4];
    s32 unk88;
};
extern "C" u8 D_007C2DD0[];
extern "C" UnkVirt_00934B70* func_00164070(S934B70* self);
extern "C" CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" f32 func_001F93A0(const CVector_ENM_DAY& v);
extern "C" s32 func_00279060(UnkVirt_00934B70* o, s32 a, s32 b, s32 c);
extern "C" void func_00932A30(UnkVirt_00934B70* o);
extern "C" void func_00932C00(UnkVirt_00934B70* o, s32 a);
extern "C" CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* a, const void* b);
static inline const CVector_ENM_DAY* Addr(const CVector_ENM_DAY& r) { return &r; }
static inline bool IsFar(S934B70* self, UnkVirt_00934B70* o) {
    CVector_ENM_DAY a(o->unk520);
    CVector_ENM_DAY b(self->unk60);
    b.y = a.y;
    f32 len = func_001F93A0(CVector_ENM_DAY(Addr(func_008D0AE0(b, o->unk520))));
    return 50.0f <= len;
}
extern "C" void EnmEggFighterMissile_CStateRunAway_vfunc05_ENM_DAY(S934B70* self) {
    UnkVirt_00934B70* o = func_00164070(self);
    if (self->unk88 == 0) {
        if (!IsFar(self, o)) {
            o->unk548 += func_00279060(o, o->unk548, self->unk80, 0x222);
            func_00932A30(o);
            o->unkAA0.x = 1.5f * self->unk70;
            o->unkAA0.z = 1.5f * self->unk78;
            func_00932C00(o, 0);
        } else {
            o->v26(3, 1, 0, 0.2f);
            func_008CF260(&o->unkAA0, D_007C2DD0);
            self->unk88 = 1;
            o->unkA90 = 0;
        }
    }
}
