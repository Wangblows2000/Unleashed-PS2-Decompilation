#include "common.h"
struct O_B { u8 unk0[0x1c]; };
struct O : O_B {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual s32 v28();
    u8 unk20[0xBBC - 0x20]; s32 unkBBC;
};
extern f32 D_00870468;
extern "C" void func_0098E5D0(O*, s32, s32, s32, f32);
extern "C" void func_009913C0(O*);
extern "C" void func_0098C910(O* s) {
    if (s->v28()) {
        func_0098E5D0(s, 0xF, 0, 0, D_00870468);
        func_009913C0(s);
        s->unkBBC = 2;
    }
}
