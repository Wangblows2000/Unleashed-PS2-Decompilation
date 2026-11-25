// Family template: state entry: e = func_@A0@() (owner, vptr at +0x1C); this->unk5C = 0; e->SetMotion-like
// v26(0, 1, 0, 0.2f); func_@A1@(e, &e->unkAA8, 0, 1). Slot and callee roles UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W10_ENEMY
#define DEF_W10_ENEMY
struct W10EnemyBase {
    u8 unk0[4];
    u16 unk4;
    u8 unk6[0x1C - 6];
};
struct W10Enemy : W10EnemyBase {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25();
    virtual void SetMotion(s32 id, s32 a, s32 b, f32 blend);   // slot 26 (+0x70)
    virtual void v27();
    virtual s32 v28();                                          // slot 28 (+0x78)
    virtual void v29(); virtual void v30();
    virtual void v31(f32 a);                                    // slot 31 (+0x84)
    virtual f32 v32();                                          // slot 32 (+0x88)
    virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36();
    virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40();
    virtual void v41();
    virtual void v42();                                         // slot 42 (+0xB0)
    u8 unk20[0xAC8 - 0x20];
    u32 unkAC8;
    u8 unkACC[0xB00 - 0xACC];
    u8 unkB00[16];
};
#endif
#ifndef DEF_W10_STATE
#define DEF_W10_STATE
struct W10State {
    u8 unk0[0x5C];
    u32 unk5C;
};
#endif
extern "C" W10Enemy* func_@A0@();
extern "C" void func_@A1@(W10Enemy* e, void* p, s32 a, s32 b);
extern "C" void func_@SELF@(W10State* self) {
    W10Enemy* e = func_@A0@();
    self->unk5C = 0;
    e->SetMotion(0, 1, 0, 0.2f);
    func_@A1@(e, (u8*)e + 0xAA8, 0, 1);
}
