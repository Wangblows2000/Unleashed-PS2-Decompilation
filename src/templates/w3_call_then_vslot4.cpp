// Family template: calls func_@A0@(this), then virtual slot 4 on this (vptr at offset 0; virtual slot 4 = vtable +0x18). Typical of an
// override that chains a base implementation and another virtual. Real class and names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W3_UNKVSLOTS32
#define DEF_W3_UNKVSLOTS32
struct UnkVSlots32 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
};
#endif
extern "C" void func_@A0@(UnkVSlots32* self);
extern "C" void func_@SELF@(UnkVSlots32* self) {
    func_@A0@(self);
    self->v4();
}
