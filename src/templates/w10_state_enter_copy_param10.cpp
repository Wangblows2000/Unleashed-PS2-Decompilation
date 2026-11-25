// Family template: state entry: e = func_@A0@(this) (owner); func_@A1@(&this->unk60, name-like C_@A3@ at e + @N0@)
// (copy discarded); unk70 = 0; f5C = e->unkC34->f10; e->v26(@N1@, 1, 0, 0.2f); func_@A0@(this)->unkAA8 = 1.
// Roles UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A3@ {
    u32 unk0[3];
    virtual ~C_@A3@() {}
    virtual void unk_v1();
};
#ifndef DEF_W10_ENEMY_P2
#define DEF_W10_ENEMY_P2
struct W10Ep2Param {
    u8 unk0[0x10];
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
};
struct W10Ep2Base {
    u8 unk0[0x1C];
};
struct W10Ep2State {
    u8 unk0[0x5C];
    f32 unk5C;
    u8 unk60[0x10];
    u32 unk70;
    u8 unk74[0xC];
    f32 unk80;
    f32 unk84;
    u32 unk88;
};
#endif
struct W10Ep2Enemy_@SELF@ : W10Ep2Base {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25();
    virtual void SetMotion(s32 id, s32 a, s32 b, f32 blend);
    u8 unk20[0xAA8 - 0x20];
    u32 unkAA8;
    u8 unkAAC[0xAE0 - 0xAAC];
    C_@A3@ unkAE0;
    u8 unkAF0[0xC34 - 0xAF0];
    W10Ep2Param* unkC34;
};
extern "C" W10Ep2Enemy_@SELF@* func_@A0@(W10Ep2State* s);
extern "C" C_@A3@ func_@A1@(void* dst, const C_@A3@& src);
extern "C" void func_@SELF@(W10Ep2State* self) {
    W10Ep2Enemy_@SELF@* e = func_@A0@(self);
    func_@A1@(self->unk60, *(C_@A3@*)((u8*)e + @N0@));
    self->unk70 = 0;
    self->unk5C = e->unkC34->unk10;
    e->SetMotion(@N1@, 1, 0, 0.2f);
    W10Ep2Enemy_@SELF@* e2 = func_@A0@(self);
    e2->unkAA8 = 1;
}
