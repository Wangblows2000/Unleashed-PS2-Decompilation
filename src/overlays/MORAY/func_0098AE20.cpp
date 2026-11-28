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
    virtual void v26(s32 a, s32 b, s32 c, f32 d);
    virtual void v27();
    virtual s32 v28();
    u8 unk20[0xA84 - 0x20]; s32 unkA84; u8 pad[0xBEC - 0xA88]; s32 unkBEC;
};
extern "C" void func_0098D780(O*, s32, s32, s32);
extern "C" void func_0098AE20(O* s) {
    if (s->v28()) {
        s->v26(0x13, 1, 0, 1.0f);
        func_0098D780(s, 0x1D1FAE, 0, -1);
        s->unkA84 = 0;
        s->unkBEC = 2;
    }
}
