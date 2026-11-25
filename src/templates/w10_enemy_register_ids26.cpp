// Family template: node = func_@A0@(1, @N0@) (parameter lookup); local s32 ids[26] = {0..25} (copied from .rodata);
// this->v35(node, ids, 26, D_@A1@) through the vptr at +0x1C (D_ = model/name string).
// Roles UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W10_ENEMY35
#define DEF_W10_ENEMY35
struct W10Enemy35Base {
    u8 unk0[0x1C];
};
struct W10Enemy35 : W10Enemy35Base {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(void* node, const s32* ids, s32 n, const char* name);
};
#endif
extern "C" void* func_@A0@(s32 a, s32 b);
extern "C" const char D_@A1@[];
extern "C" void func_@SELF@(W10Enemy35* self) {
    void* node = func_@A0@(1, @N0@);
    s32 ids[26] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25};
    self->v35(node, ids, 26, D_@A1@);
}
