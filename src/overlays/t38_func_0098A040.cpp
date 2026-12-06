#include "common.h"
struct CVector_RAYBIRD { f32 x, y, z; virtual ~CVector_RAYBIRD() {} };
struct M { u8 p[0x70]; f32 f70; };
struct S_B { u8 unk0[0x1c]; };
struct S : S_B {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual void v26(f32 f, s32 a, s32 b, s32 c);
    u8 p0[0xC8 - 0x20]; f32 fC8; u8 pq[0x594 - 0xCC]; void* w594; u8 pz[0x9A0 - 0x598];
    s32 w9A0; u8 p2[0x9B0 - 0x9A4]; f32 f9B0; f32 f9B4; f32 f9B8; u8 p3[0x9C0 - 0x9BC];
    u8 u9C0[0x10]; u8 u9D0[0x10]; u8 p5[0xAB8 - 0x9E0]; f32 fAB8; u8 p6[0xAC4 - 0xABC]; M* wAC4;
    u8 p8[0xBD0 - 0xAC8]; u8 uBD0[0x10]; u8 p9[0xC6C - 0xBE0]; s32 wC6C; u8 pa[0xC74 - 0xC70]; s32 wC74;
    u8 pb[0xCB4 - 0xC78]; f32 fCB4; f32 fCB8;
};
extern "C" void func_00447460(M*, f32);
extern "C" CVector_RAYBIRD func_00985180(const void*, const void*);
extern "C" CVector_RAYBIRD func_009861C0(const void*, const void*);
extern "C" CVector_RAYBIRD func_009861D0(const void*, const void*);
extern "C" CVector_RAYBIRD func_009860F0(const void*, f32);
extern "C" CVector_RAYBIRD func_00989490(const void*, f32);
extern "C" f32 func_0039C0D0(void*);
extern "C" f32 func_001EC4E0(f32);
extern "C" void func_00986960(S*);
extern "C" void func_0098A040(S* s) {
    if (s->wAC4->f70 > -8.0f) s->f9B0 = s->f9B0 + 0.02f;
    func_00447460(s->wAC4, s->f9B0);
    switch (s->w9A0) {
    case 0:
        if (s->f9B4 >= s->f9B8) {
            s->v26(0.2f, 0xA, 1, 0);
            s->f9B4 = 0.0f;
            s->f9B8 = 1.5f;
            s->w9A0++;
        }
        break;
    case 1:
        if (s->f9B4 < s->f9B8) {
            func_00985180(s->uBD0, &func_009861D0(&func_00989490(&func_009860F0(&func_009861C0(s->u9D0, s->u9C0), s->f9B4), s->f9B8), s->u9C0));
        } else {
            s->v26(0.2f, 9, 0, 0);
            s->f9B4 = 0.0f;
            s->f9B8 = func_001EC4E0(s->fAB8 * func_0039C0D0(s->w594));
            func_00985180(s->uBD0, s->u9D0);
            s->f9B0 = -0.1f;
            s->w9A0++;
        }
        break;
    case 2:
        if (s->f9B4 >= s->f9B8) {
            s->v26(0.1f, 0x11, 1, 0);
            if (s->wC74 == 0) {
                s->wC6C = 1;
                s->fCB8 = 0.2f;
                s->fCB4 = 1.0f;
            } else if (s->wC74 == 1 && s->fC8 <= 40.0f) {
                s->wC6C = 2;
                s->fCB8 = 0.2f;
                s->fCB4 = 0.8f;
            } else {
                s->wC6C = 0;
            }
            func_00986960(s);
            return;
        }
        break;
    }
    s->f9B4 += func_001EC4E0(s->fAB8);
}
