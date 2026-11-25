// Family template: `func_@A0@(this->m@N0@->v34());` -- the member object (vptr at +0x1C after 0x1C bytes of
// data) is asked for a pointer through its virtual at vtable +0x90; the result goes to func_@A0@.
// Class and method names unknown (generated placeholder class).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W4V1C_B
#define DEF_W4V1C_B
struct W4V1C_B {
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
    virtual void unk_v27();
    virtual void unk_v28();
    virtual void unk_v29();
    virtual void unk_v30();
    virtual void unk_v31();
    virtual void unk_v32();
    virtual void unk_v33();
    virtual void* unk_v34();
};
#endif
extern "C" void func_@A0@(void* p);
extern "C" void func_@SELF@(u8* self) {
    func_@A0@((*(W4V1C_B**)(self + @N0@))->unk_v34());
}
