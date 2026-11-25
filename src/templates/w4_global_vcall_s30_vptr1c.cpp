// Family template: `if (D_@A0@) D_@A0@->v10();` -- the global object pointer (small data) is asked to run its
// virtual at vtable +0x30 (vptr at +0x1C after 0x1C bytes of data). Class and method names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4V1C_C
#define DEF_W4V1C_C
struct W4V1C_C {
    u8 unk0[0x1C];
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
};
#endif
extern W4V1C_C* D_@A0@;
extern "C" void func_@SELF@(void) {
    if (D_@A0@) {
        D_@A0@->unk_v10();
    }
}
