// Family template: o = func_@A0@(); if (o->vslot28()) func_@A1@(o, 0); vptr at +0x1C.
// SYMBOL: func_@SELF@
#include "common.h"
struct W20OwnerBase { u8 unk0[0x1C]; };
struct W20Owner_@SELF@ : W20OwnerBase {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual int v28();
};
extern "C" W20Owner_@SELF@* func_@A0@();
extern "C" void func_@A1@(void* o, int v);
extern "C" void func_@SELF@() {
    W20Owner_@SELF@* o = func_@A0@();
    if (o->v28()) func_@A1@(o, 0);
}
