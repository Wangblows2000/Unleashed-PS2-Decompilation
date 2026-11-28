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
    u8 unk20[0xA60 - 0x20]; s32 unkA60; u8 pad[0xA84 - 0xA64]; f32 unkA84; u8 pad2[0xBEC - 0xA88]; s32 unkBEC;
};
extern "C" f32 func_0098D120(O*);
extern "C" void func_0098B1D0(O* s) {
    if (s->unkA84 < func_0098D120(s)) return;
    s->v26(0x10, 0, 0, 1.0f);
    s->unkA84 = 0;
    s->unkA60 = 1;
    s->unkBEC = 6;
}
