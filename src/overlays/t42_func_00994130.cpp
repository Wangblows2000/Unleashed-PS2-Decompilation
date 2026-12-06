#include "common.h"
struct CVector_MORAY {
    f32 x, y, z;
    virtual ~CVector_MORAY() {}
};
struct M { u8 b[64]; };
class S {
public:
    u16 u0; u16 p2; u16 h4; u16 p6; u8 p8[0x1C - 8];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    u8 p20[0x4D0 - 0x20]; M u4D0; u8 p510[0x638 - 0x510];
    s32 u638; s32 u63C; s32 u640; s32 u644; s32 u648; u8 p64C[4]; s32 u650; s32 u654; s32 u658; s32 u65C; s32 u660; s32 u664; void* u668;
};
extern "C" void func_00994B50(S*);
extern "C" void func_00993A90(S*);
extern "C" void func_00279180(S*);
extern "C" void func_0023B040(S*, s32, M*);
extern "C" void func_002784C0(S*);
extern "C" void func_002F3A00(void*, f32);
extern "C" void func_002F39E0(void*, M*);
extern "C" void func_001FA490(M*, const void*);
extern "C" void func_001FA0D0(M*, f32, f32, f32);
extern "C" CVector_MORAY func_001F9D00(const void*);
extern "C" u8 func_002AF860(void*, s32);
extern "C" void func_002AFA30(void*, s32, M*);
extern "C" void func_002AFC50(void*, s32);
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void* D_00873234;
extern "C" s8 D_00874350;
extern "C" u8 D_009A6450[];
extern "C" u8 D_009A64E0[];
static inline void* inst() {
    if (D_00873234 == 0) {
        if (D_00874350 == 0) {
            func_002AF3C0(D_009A6450);
            func_00539F80(D_009A6450, (void*)func_002AF400, D_009A64E0);
            D_00874350 = 1;
        }
        D_00873234 = D_009A6450;
    }
    return D_00873234;
}
extern "C" void func_00994130(S* s) {
    if (s->u654 == 0 && s->u65C == 0) {
        func_00994B50(s);
        if (--s->u650 == 0) s->v34();
        func_00993A90(s);
        func_00279180(s);
        func_002AFA30(inst(), s->u640, &s->u4D0);
        func_0023B040(s, s->u638, &s->u4D0);
        M m;
        func_001FA490(&m, &s->u4D0);
        func_001FA0D0(&m, 0.0f, 1.05f, 0.0f);
        func_002AFA30(inst(), s->u644, &m);
        func_0023B040(s, s->u63C, &m);
        func_002784C0(s);
        func_002F3A00(s->u668, 4.0f);
        func_002F39E0(s->u668, &s->u4D0);
    } else {
        M m;
        func_001FA490(&m, &s->u4D0);
        func_001FA0D0(&m, 0.0f, 1.05f, 0.0f);
        func_002AFA30(inst(), s->u644, &m);
        func_0023B040(s, s->u63C, &m);
        if (func_002AF860(inst(), s->u648) == 0) s->h4 |= 1;
        if (s->u658 == 1 && s->u664 == 0) s->u660 = 1;
    }
    if (func_001F9D00(&s->u4D0).y <= -10.0f) {
        func_002AFC50(inst(), s->u640);
        func_002AFC50(inst(), s->u644);
        s->h4 |= 1;
    }
}
