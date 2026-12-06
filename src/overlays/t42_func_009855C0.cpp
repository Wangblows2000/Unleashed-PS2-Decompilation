#include "common.h"
struct CVector_MORAY {
    f32 x, y, z;
    virtual ~CVector_MORAY() {}
};
struct M { u8 b[64]; };
struct S { u8 p0[0x10A0]; s32 w10A0[5]; };
extern "C" char D_007C2DE0[];
extern "C" s32 D_009A6400[];
extern "C" void func_001FA490(M*, const void*);
extern "C" void func_00987980(S*, s32, M*);
extern "C" s32 func_00680488();
extern "C" void func_001F9FE0(M*, s32);
extern "C" void func_001F9EC0(M*, s32);
extern "C" void func_001FA0D0(M*, f32, f32, f32);
extern "C" CVector_MORAY func_001F9D00(const M*);
extern "C" void func_001F9D70(M*, const CVector_MORAY*);
extern "C" void func_001FA090(M*, f32, f32, f32);
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" s32 func_002AF780(void*, s32, void*, s32, s32);
extern "C" void* D_00873234;
extern "C" s8 D_00874350;
extern "C" u8 D_009A6450[];
extern "C" u8 D_009A6440[];
static inline void* inst() {
    if (D_00873234 == 0) {
        if (D_00874350 == 0) {
            func_002AF3C0(D_009A6450);
            func_00539F80(D_009A6450, (void*)func_002AF400, D_009A6440);
            D_00874350 = 1;
        }
        D_00873234 = D_009A6450;
    }
    return D_00873234;
}
extern "C" void func_009855C0(S* s) {
    for (u32 i = 0; i < 5; i++) {
        u32 j = 0;
        goto test;
    body: {
            M m;
            func_001FA490(&m, D_007C2DE0);
            func_00987980(s, D_009A6400[i], &m);
            if (i == 0) {
                func_001F9FE0(&m, (s32)(182.04443f * ((f32)(func_00680488() % 360) + 360.0f * (f32)j)));
                func_001FA0D0(&m, 0.0f, 2.5f, 0.0f);
            } else {
                func_001F9EC0(&m, (s32)(182.04443f * ((f32)(func_00680488() % 360) + 360.0f * (f32)j)));
                func_001FA0D0(&m, 0.0f, 0.0f, 2.5f);
            }
            M m2;
            func_001FA490(&m2, D_007C2DE0);
            func_001F9D70(&m2, &func_001F9D00(&m));
            func_001FA090(&m2, 1.0f, 1.0f, 1.0f);
            s->w10A0[i + j] = func_002AF780(inst(), 0x92, &m2, 0, 0);
        }
        j++;
    test:
        if (j < 1) goto body;
    }
}
