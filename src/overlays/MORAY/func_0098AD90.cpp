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
    u8 pad3[0xC80 - 0xBF0]; s32 unkC80; u8 pad4[0xCF8 - 0xC84]; s32 unkCF8; u8 pad5[0xDAC - 0xCFC]; s32 unkDAC;
};

extern "C" s32 func_00680488();
extern "C" s32 func_0098D250(O*);
extern "C" void func_0098AD90(O* s) {
    s->v26(0x12, 0, 0, 0.2f);
    s->unkA84 = 0;
    s->unkDAC = func_00680488() % 2;
    if (s->unkC80 == 1) s->unkDAC = 0;
    s->unkCF8 = func_0098D250(s);
    s->unkA78 = 0;
    s->unkA7C = 0;
    s->unkBEC = 1;
}
