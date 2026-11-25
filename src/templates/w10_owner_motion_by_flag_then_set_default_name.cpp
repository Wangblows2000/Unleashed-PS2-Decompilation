// Family template: e = func_@A0@() (owner, vptr at +0x1C); e->v26(*(u32*)((u8*)e + @N2@) ? @N0@ : @N1@, 0, 0, 0.2f); then
// func_@A1@(&e->unkB00, D_@A2@) (name-like class C_@A3@ assigned, copy discarded). Roles UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
struct C_@A3@ {
    u32 unk0[3];
    virtual ~C_@A3@() {}
    virtual void unk_v1();
};
#ifndef DEF_W10_ENEMY27
#define DEF_W10_ENEMY27
struct W10Enemy27Base {
    u8 unk0[0x1C];
};
struct W10Enemy27 : W10Enemy27Base {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25();
    virtual void v26(s32 id, s32 a, s32 b, f32 blend);
    virtual void v27(s32 id, s32 a, s32 b, f32 blend);
    u8 unk20[0xB00 - 0x20];
    u8 unkB00[16];
};
#endif
extern "C" W10Enemy27* func_@A0@();
extern "C" const C_@A3@ D_@A2@;
extern "C" C_@A3@ func_@A1@(void* dst, const C_@A3@& src);
extern "C" void func_@SELF@() {
    W10Enemy27* e = func_@A0@();
    e->v26(*(u32*)((u8*)e + @N2@) ? @N0@ : @N1@, 0, 0, 0.2f);
    func_@A1@(e->unkB00, D_@A2@);
}
