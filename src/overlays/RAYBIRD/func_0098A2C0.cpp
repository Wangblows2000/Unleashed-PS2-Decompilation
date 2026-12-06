#include "common.h"
struct M { u8 p[0xB8]; s32 wB8; };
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
    u8 p0[0x594 - 0x20]; void* w594; u8 p1[0x9A0 - 0x598]; s32 w9A0; u8 p2[0x9B4 - 0x9A4]; s32 w9B4; f32 f9B8; u8 p3[0x9C0 - 0x9BC]; u8 u9C0[0x10]; u8 u9D0[0x10]; u8 p4[0xAB4 - 0x9E0]; s32 wAB4; f32 fAB8; u8 p5[0xAC4 - 0xABC]; M* wAC4; u8 p6[0xBA4 - 0xAC8]; s32 wBA4; u8 p7[0xBD0 - 0xBA8]; u8 uBD0[0x10]; u8 p8[0xC10 - 0xBE0]; s32 wC10; u8 p9[0xC6C - 0xC14]; s32 wC6C; };
extern "C" void func_001F94C0(void*);
struct CVector_RAYBIRD { f32 x, y, z; CVector_RAYBIRD(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector_RAYBIRD() {} };
extern "C" void func_00447FE0(void*, s32, s32, f32);
extern "C" f32 func_0039C0D0(void*);
extern "C" f32 func_001EC4E0(f32);
extern "C" CVector_RAYBIRD func_00985180(const void*, const void*);
extern "C" CVector_RAYBIRD func_009861D0(const void*, const void*);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern "C" void func_0098A2C0(S* s) {
    func_00447FE0(s->wAC4, 0, 0, 0.0f);
    s->wAC4->wB8 = 0;
    s->v26(0.2f, 5, 0, 0);
    s->w9B4 = 0;
    s->f9B8 = func_001EC4E0(s->fAB8 * (func_0039C0D0(s->w594) - 1.0f));
    s->w9A0 = 0;
    func_00985180(s->u9C0, s->uBD0);
    func_00985180(s->u9D0, &func_009861D0(s->uBD0, &CVector_RAYBIRD(0.0f, 0.0f, 10.0f)));
    s->wAB4 = 0;
    s->wBA4 = 0;
    if (s->wC10 != 0) {
        func_002C5C30(0x1720A9, 0, 0, 0);
        s->wC10 = 0;
    }
    s->wC6C = 0;
}
