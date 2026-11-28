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
    u8 unk20[0xA78 - 0x20]; s32 unkA78; s32 unkA7C; u8 pad[4]; s32 unkA84; u8 pad2[0xBEC - 0xA88]; s32 unkBEC;
    u8 pad3[0xCF8 - 0xBF0]; s32 unkCF8; u8 pad4[0xD08 - 0xCFC]; s32 unkD08;
};

extern "C" s32 func_00680488();
extern "C" s32 func_0098CAE0(O*);
extern "C" void func_009886D0(O* s) {
    s->v26(8, 0, 0, 0.2f);
    s32 r = func_00680488() % 3;
    s->unkD08 = r;
    s->unkCF8 = func_0098CAE0(s);
    s->unkA78 = 0;
    s->unkA7C = 0;
    s->unkA84 = 0;
    s->unkBEC = 1;
}
