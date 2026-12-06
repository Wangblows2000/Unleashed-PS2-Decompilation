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
    u8 unk20[0xA60 - 0x20]; f32 unkA60; u8 pad[0xB10 - 0xA64]; u8 unkB10[16]; u8 pad2[0xCC0 - 0xB20]; u8 unkCC0[16];
};
struct CVector_PHOENIX { u32 unk0[3]; virtual ~CVector_PHOENIX() {} virtual void unk_v1(); };
extern "C" CVector_PHOENIX func_00984190(void* a, void* b);
extern "C" void func_001F94D0(void*, f32);
extern "C" void func_00995B40(O*, s32, s32, s32);
extern "C" void func_0099A9A0(O* s) {
    if (s->v28()) {
        func_00984190(s->unkB10, s->unkCC0);
        *(s32*)(s->unkB10 + 4) = 0;
        func_001F94D0(s->unkB10, s->unkA60);
        func_00995B40(s, 3, 4, 0);
    }
}
