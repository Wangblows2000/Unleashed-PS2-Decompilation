#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
struct M8FD160 { u32 w[16]; M8FD160(const M8FD160& o); };
struct S8FD160 { u8 pad[0xC]; f32 unkC; };
class UnkVirt_008FD160 {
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
    virtual void v24();
    virtual void v25();
    virtual void v26(s32 a, s32 b, s32 c, f32 f);
    virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual s32 v36(s32 id);
    u8 pad20[0x4D0 - 0x20];
    u8 unk4D0[0x9DC - 0x4D0];
    s32 unk9DC;
    u8 pad9E0[0xAA8 - 0x9E0];
    s32 unkAA8;
    s32 unkAAC;
    u8 padAB0[0xAB8 - 0xAB0];
    s32 unkAB8;
    u8 padABC[0xB10 - 0xABC];
    CVector_ENM_DAY unkB10;
    u8 padB20[0xB80 - 0xB20];
    s32 unkB80;
    u8 padB84[0xC34 - 0xB84];
    S8FD160* unkC34;
};
struct O8FD160 {
    u8 pad0[0x5C];
    f32 unk5C;
    u8 unk60[0x10];
};
extern "C" UnkVirt_008FD160* func_00164070(O8FD160* s);
extern "C" void func_008F2240(UnkVirt_008FD160* o, s32 a);
extern "C" CVector_ENM_DAY func_001F9C80(void* m);
extern "C" CVector_ENM_DAY func_008CF260(void* a, const CVector_ENM_DAY& b);
extern "C" s32 func_00680488();
extern "C" M8FD160 func_001FA2C0(s32 ang);
extern "C" CVector_ENM_DAY func_008D5DE0(const M8FD160& m, const CVector_ENM_DAY& v);
extern "C" void EnmEggFighterShield_CStateWander_vfunc04_ENM_DAY(O8FD160* self) {
    UnkVirt_008FD160* o = func_00164070(self);
    s32 id = o->unkAB8 ? 0x19 : 0xA;
    if (!o->v36(id)) o->v26(id, 1, 0, 0.2f);
    self->unk5C = o->unkC34->unkC;
    func_008F2240(o, 1);
    if (o->unkAAC == 1) {
        func_008CF260(self->unk60, func_001F9C80(o->unk4D0));
        o->unkAAC = 0;
    } else {
        f32 ang;
        if (o->unk9DC == 1) {
            ang = 180.0f;
        } else if (o->unkB80 == 1) {
            ang = 135.0f + (f32)(func_00680488() % 90);
        } else {
            ang = (f32)(func_00680488() % 360);
        }
        M8FD160 r = func_001FA2C0((s32)(182.04445f * ang));
        func_008CF260(self->unk60, func_008D5DE0(r, o->unkB10));
    }
    o = func_00164070(self);
    o->unkAA8 = 1;
}
