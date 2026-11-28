#include "common.h"
struct M { u8 p[0xB8]; f32 fB8; f32 fBC; };
struct S_B { u8 unk0[0x1c]; };
struct S : S_B {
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
    virtual void v26(f32 f, s32 a, s32 b, s32 c);
 u8 p0[0x994 - 0x20]; u32 w994; u8 p1[0xAC4 - 0x998]; M* wAC4; u8 uAC8[0x3C]; s32 wB04; u8 p3[8]; u8 uB10[4]; u8 p4[0xC9C - 0xB14]; s32 wC9C; };
extern "C" void func_0048D690(void*);
extern "C" void func_00490440(void*);
extern "C" void func_0098ACF0(S* s) {
    switch (s->w994) {
    case 1:
        func_0048D690(s->uAC8);
        func_00490440(s->uB10);
        s->wB04 = s->wC9C;
        s->v26(0.2f, 0x11, 1, 0);
        break;
    case 2:
        func_0048D690(s->uAC8);
        func_00490440(s->uB10);
        s->wB04 = s->wC9C;
        s->v26(0.2f, 0x11, 1, 0);
        break;
    case 3:
        s->wB04 = 0;
        func_0048D690(s->uAC8);
        break;
    case 4:
        func_0048D690(s->uAC8);
        break;
    case 5:
        s->wAC4->fB8 = 8.0f;
        s->wAC4->fBC = 13.0f;
        break;
    }
}
