#include "common.h"
struct M { u8 p[0x70]; f32 f70; };
struct V3 { f32 x, y, z; void set(f32 a, f32 b, f32 c) { x = a; y = b; z = c; } };
struct S_B { u8 unk0[0x1c]; };
struct S : S_B {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25();
    virtual void v26(f32 f, s32 a, s32 b, s32 c);
    u8 p0[0x9A0 - 0x20]; s32 w9A0; s32 w9A4; u8 p1[0x9AC - 0x9A8]; f32 f9AC; u8 p2[0x9E0 - 0x9B0]; s32 w9E0;
    u8 p3[0xAC4 - 0x9E4]; M* wAC4; u8 uAC8[0x34]; s32 wAFC; u8 p4[0xB10 - 0xB00]; u8 uB10[0x24]; s32 wB34;
    u8 p5[0xBA0 - 0xB38]; s32 wBA0; u8 p6[0xBD0 - 0xBA4]; f32 fBD0; u8 p7[4]; f32 fBD8; u8 p8[0xBF0 - 0xBDC];
    V3 vBF0; u8 p9[0xC70 - 0xBFC]; s32 wC70;
};
extern void* D_00873260;
extern "C" void func_00447460(M*, f32);
extern "C" s32 func_00986A00(S*, f32, f32);
extern "C" void func_0048D2E0(void*, s32, s32, s32, f32);
extern "C" void func_004903A0(void*, f32);
extern "C" s32 func_0048D910(void*);
extern "C" s32 func_00680488();
extern "C" void func_002C1A00(void*, s32, s32);
extern "C" void func_00986960(S*);
extern "C" void func_00988350(S* s) {
    if (s->w9A0 != 0 && s->wC70 == 2) {
        M* m = s->wAC4;
        if (!(m->f70 <= -2.2f)) func_00447460(m, 2.2f + m->f70);
    }
    switch (s->w9A0) {
    case 0:
        if (func_00986A00(s, 10.0f, 0.2f)) {
            func_0048D2E0(s->uAC8, 0, s->w9E0, 1, 1.0f);
            if (s->wC70 == 2) func_004903A0(s->uB10, 1.0f);
            s->w9A0++;
        }
        break;
    case 1:
        if (!func_0048D910(s->uAC8)) {
            s->v26(0.2f, 0xD, 1, 0);
            s32 b;
            switch (func_00680488() % 2) { case 0: b = 1; break; default: b = 0; break; }
            func_002C1A00(D_00873260, 5, b);
            s->w9A0++;
        }
        break;
    case 2:
        if (s->wB34) s->wBA0 = !s->wBA0;
        s32 b = ~s->wAFC != 0;
        if (b) {
            if (s->w9A4) {
                s->fBD0 += s->f9AC;
                if (s->fBD0 >= 5.0f) { s->fBD0 = 5.0f; s->w9A4 = !s->w9A4; }
            } else {
                s->fBD0 -= s->f9AC;
                if (s->fBD0 <= -5.0f) { s->fBD0 = -5.0f; s->w9A4 = !s->w9A4; }
            }
        } else {
            func_00986960(s);
        }
        break;
    }
    s->vBF0.set(s->fBD0, 0.0f, s->fBD8);
}
