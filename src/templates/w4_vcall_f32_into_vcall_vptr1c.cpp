// Family template: `this->v27(this->v1());` on a class whose vptr sits at +0x1C (after 0x1C bytes of data):
// the float returned by the virtual at vtable +0xC is passed to the virtual at vtable +0x74.
// Class and method names unknown (generated placeholder class).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4V1C_A
#define DEF_W4V1C_A
struct W4V1C_A {
    u8 unk0[0x1C];
    virtual void unk_v0();
    virtual f32 unk_v1();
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
    virtual void unk_v14();
    virtual void unk_v15();
    virtual void unk_v16();
    virtual void unk_v17();
    virtual void unk_v18();
    virtual void unk_v19();
    virtual void unk_v20();
    virtual void unk_v21();
    virtual void unk_v22();
    virtual void unk_v23();
    virtual void unk_v24();
    virtual void unk_v25();
    virtual void unk_v26();
    virtual void unk_v27(f32 v);
};
#endif
extern "C" void func_@SELF@(W4V1C_A* self) {
    self->unk_v27(self->unk_v1());
}
