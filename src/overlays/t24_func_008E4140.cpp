#include "common.h"
struct S8E4140 { u8 raw[0x10]; };
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(const S8E4140* in);
    virtual ~CVector_ENM_DAY() {}
};
extern "C" void func_00517E30(CVector_ENM_DAY* out, const S8E4140* in);
inline CVector_ENM_DAY::CVector_ENM_DAY(const S8E4140* in) {
    func_00517E30(this, in);
}
struct M8E4140 { u32 w[16]; M8E4140(const M8E4140& o); };
class UnkVirt_008E4140 {
public:
    u8 pad0[0x1C];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void* v24();
    u8 pad20[0x99C - 0x20];
    S8E4140 unk99C;
    u8 pad9AC[0x9D4 - 0x9AC];
    s32 unk9D4;
    u8 pad9D8[0x9DC - 0x9D8];
    s32 unk9DC;
    u8 pad9E0[0x9E4 - 0x9E0];
    f32 unk9E4;
    u8 pad9E8[0xA8C - 0x9E8];
    s32 unkA8C;
    s32 unkA90;
    u8 padA94[0xA9C - 0xA94];
    f32 unkA9C;
    u8 padAA0[0xAB0 - 0xAA0];
    u8 unkAB0[0x10];
    CVector_ENM_DAY unkAC0;
    CVector_ENM_DAY unkAD0;
};
struct O8E4140 {
    u8 pad0[0x60];
    u8 unk60[0x20];
    f32 unk80;
    f32 unk84;
    u8 pad88[4];
    s32 unk8C;
    u8 pad90[0x10];
    s32 unkA0;
    u8 padA4[0xC];
    u8 unkB0[0x10];
};
extern "C" char D_007C2DD0[];
extern "C" UnkVirt_008E4140* func_00164070(O8E4140* s);
extern "C" CVector_ENM_DAY func_001F9C80(void* m);
extern "C" CVector_ENM_DAY func_008CF260(void* a, const CVector_ENM_DAY& b);
extern "C" s32 func_00680488();
extern "C" M8E4140 func_001FA2C0(s32 ang);
extern "C" CVector_ENM_DAY func_008D5DE0(const M8E4140& m, const CVector_ENM_DAY& v);
extern "C" void func_008E2E80(UnkVirt_008E4140* o, s32 a);
extern "C" void EnmSpinnerBase_CStateMoveWander_vfunc04_ENM_DAY(O8E4140* self) {
    UnkVirt_008E4140* o = func_00164070(self);
    self->unk80 = o->unk9E4;
    self->unk84 = o->unkA9C;
    self->unk8C = 0;
    if (o->unkA90 == 1) {
        func_008CF260(self->unk60, func_001F9C80(o->v24()));
        o->unkA90 = 0;
        self->unkA0 = 0;
    } else {
        f32 ang = o->unk9D4 ? 180.0f : 150.0f + (f32)(func_00680488() % 60);
        M8E4140 r = func_001FA2C0((s32)(182.04445f * ang));
        func_008CF260(self->unk60, func_008D5DE0(r, o->unkAC0));
        self->unkA0 = 10;
    }
    func_008CF260(self->unkB0, o->unkA8C ? o->unkAD0 : CVector_ENM_DAY(&o->unk99C));
    if (!o->unk9DC) o->unkA8C = 1;
    func_008CF260(o->unkAB0, *(const CVector_ENM_DAY*)D_007C2DD0);
    func_008E2E80(o, 2);
}
