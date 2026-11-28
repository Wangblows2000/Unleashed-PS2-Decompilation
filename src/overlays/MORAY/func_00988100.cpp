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
    u8 unk20[0xA04 - 0x20]; s32 unkA04; u8 pad[0xBEC - 0xA08]; s32 unkBEC;
};
struct P { u8 unk0[0x128]; u32 unk128; };
struct Q { u8 unk0[0x594]; };
extern f32 D_00870468;
extern "C" void func_0098D780(O*, s32, s32, s32);
extern "C" void func_00988100(O* s) {
    if (((P*)*(void**)((u8*)s + 0x594))->unk128 >= 2) {
        s->v26(8, 0, 0, D_00870468);
        func_0098D780(s, 0x1F1FAE, 0, -1);
        s->unkA04 = 1;
        s->unkBEC = 2;
    }
}
