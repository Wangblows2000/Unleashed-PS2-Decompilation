// Family template: constructor with two vtable pointers (+0x1C, +0x48), written out as a plain function
// (see w10_ctor_mi_vptr1c48_word0): base constructor func_@A0@(this, a, b, d); vptrs D_@A1@ / D_@A2@; byte at
// +@N0@ = 0; this->v37() through the vptr at +0x1C; func_@A3@(this, c, e, 0.56f, 0.8f, 0.08f); this->unk0 =
// D_@A4@[0]. Returns this. Interpretation TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W10_VC37
#define DEF_W10_VC37
struct W10Vc37Base {
    u8 unk0[0x1C];
};
struct W10Vc37 : W10Vc37Base {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37();
};
#endif
extern "C" u8 D_@A1@[];
extern "C" u8 D_@A2@[];
extern "C" u32 D_@A4@[];
extern "C" void func_@A0@(W10Vc37* self, void* a, void* b, void* d);
extern "C" void func_@A3@(W10Vc37* self, void* c, void* e, f32 x, f32 y, f32 z);
extern "C" W10Vc37* func_@SELF@(W10Vc37* self, void* a, void* b, void* c, void* d, void* e) {
    func_@A0@(self, a, b, d);
    *(void**)((u8*)self + 0x1C) = D_@A1@;
    *(void**)((u8*)self + 0x48) = D_@A2@;
    *((u8*)self + @N0@) = 0;
    self->v37();
    func_@A3@(self, c, e, 0.56f, 0.8f, 0.08f);
    *(u32*)self = D_@A4@[0];
    return self;
}
