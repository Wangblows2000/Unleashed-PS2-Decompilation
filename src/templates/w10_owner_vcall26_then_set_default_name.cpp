// Family template: obj = func_@A0@() (owner/manager getter); obj->vslot26(@N0@, 0, 0, 0.2f) through a vptr at +0x1C;
// then func_@A1@(&obj->unkB00, D_@A2@) (assigns the 16-byte name-like class C_@A3@ and returns a copy, which is
// discarded). Roles TENTATIVE (layout from the code).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W10_OWNER_VCALL26
#define DEF_W10_OWNER_VCALL26
struct W10OvBase {
    u8 unk0[0x1C];
};
#endif
struct C_@A3@ {
    u32 unk0[3];
    virtual ~C_@A3@() {}
    virtual void unk_v1();
};
struct W10OvObj_@SELF@ : W10OvBase {
    virtual void unk_v0();  virtual void unk_v1();  virtual void unk_v2();  virtual void unk_v3();
    virtual void unk_v4();  virtual void unk_v5();  virtual void unk_v6();  virtual void unk_v7();
    virtual void unk_v8();  virtual void unk_v9();  virtual void unk_v10(); virtual void unk_v11();
    virtual void unk_v12(); virtual void unk_v13(); virtual void unk_v14(); virtual void unk_v15();
    virtual void unk_v16(); virtual void unk_v17(); virtual void unk_v18(); virtual void unk_v19();
    virtual void unk_v20(); virtual void unk_v21(); virtual void unk_v22(); virtual void unk_v23();
    virtual void unk_v24(); virtual void unk_v25();
    virtual void unk_v26(s32 a, s32 b, s32 c, f32 d);
    u8 unk20[0xB00 - 0x20];
    u8 unkB00[16];
};
extern "C" W10OvObj_@SELF@* func_@A0@();
extern "C" const C_@A3@ D_@A2@;
extern "C" C_@A3@ func_@A1@(void* dst, const C_@A3@& src);
extern "C" void func_@SELF@() {
    W10OvObj_@SELF@* obj = func_@A0@();
    obj->unk_v26(@N0@, 0, 0, 0.2f);
    func_@A1@(obj->unkB00, D_@A2@);
}
