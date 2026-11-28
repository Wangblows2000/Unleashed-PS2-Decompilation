// Family template: if (g) g->slot14(self) with g a gp-relative global object pointer (vtable offset 0x40). Real names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19Gv_@SELF@ {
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
    virtual void unk_v14(s32 a);
};
extern W19Gv_@SELF@* D_@A0@;
extern "C" void func_@SELF@(s32 self) {
    if (D_@A0@) D_@A0@->unk_v14(self);
}
