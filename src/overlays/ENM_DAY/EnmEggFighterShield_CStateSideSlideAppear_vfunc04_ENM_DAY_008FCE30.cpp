/* w22: ENM_DAY 0x008FCE30. Owner setup: assigns a name from owner+0xAE0, copies three floats from the owner's parameter block, picks a vslot-26 argument from func_008F2030(owner) and flags the owner. Roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_DAY {
    u32 unk0[3];
    virtual ~CVector_ENM_DAY() {}
    virtual void unk_v1();
};
struct W22Param { u8 unk0[0x14]; f32 unk14; f32 unk18; f32 unk1C; };
struct W22Base { u8 unk0[0x1C]; };
struct W22O : W22Base {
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
    virtual void unk_v26(s32 a, s32 b, s32 c, f32 d);
    u8 unk20[0xAA8 - 0x20];
    u32 unkAA8;
    u8 unkAAC[0xAE0 - 0xAAC];
    CVector_ENM_DAY unkAE0;
    u8 unkAF0[0xC34 - 0xAF0];
    W22Param* unkC34;
};
struct W22S { u8 unk0[0x5C]; f32 unk5C; u8 unk60[0x70 - 0x60]; u32 unk70; u8 unk74[0x80 - 0x74]; f32 unk80; f32 unk84; u32 unk88; };
extern "C" W22O* func_00164070(void* a);
extern "C" CVector_ENM_DAY func_008CF260(void* dst, const CVector_ENM_DAY& src);
extern "C" s32 func_008F2030(void* a);
extern "C" void EnmEggFighterShield_CStateSideSlideAppear_vfunc04_ENM_DAY(W22S* self) {
    W22O* o = func_00164070(self);
    func_008CF260((u8*)self + 0x60, o->unkAE0);
    self->unk70 = 0;
    self->unk5C = o->unkC34->unk14;
    o->unk_v26(func_008F2030(o) ? 0x16 : 0x15, 0, 0, 0.2f);
    self->unk80 = o->unkC34->unk18;
    self->unk88 = 0;
    self->unk84 = o->unkC34->unk1C;
    W22O* o2 = func_00164070(self);
    o2->unkAA8 = 1;
}
