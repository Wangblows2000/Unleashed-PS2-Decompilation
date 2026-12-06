#include "common.h"
struct CVector_MORAY {
    f32 x, y, z;
    virtual ~CVector_MORAY() {}
};
struct M { u8 b[64]; };
struct S { u8 p0[0xA04]; s32 uA04; u8 pA08[0x1078 - 0xA08]; s32 w1078[2]; };
extern "C" char D_007C2DE0[];
extern "C" s32 D_009A3790[];
extern "C" void func_001FA490(M*, const void*);
extern "C" void func_00987980(S*, s32, M*);
extern "C" void func_001FA0D0(M*, f32, f32, f32);
extern "C" CVector_MORAY func_001F9D00(const M*);
extern "C" void func_001F9D70(M*, const CVector_MORAY*);
extern "C" u8 func_002AF860(void*, s32);
extern "C" void func_002AFA30(void*, s32, M*);
extern "C" void func_002AFC50(void*, s32);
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
extern "C" void func_00984F70(S* s) {
    if (s->uA04 != 4 && s->uA04 != 8) {
        M m;
        func_00987980(s, D_009A3790[0], &m);
        for (u32 i = 0; i < 2; i++) {
            if (func_002AF860(inst(), s->w1078[i]) == 1) {
                func_001FA0D0(&m, 0.0f, 0.0f, 0.5f);
                M m2;
                func_001FA490(&m2, D_007C2DE0);
                func_001F9D70(&m2, &func_001F9D00(&m));
                func_002AFA30(inst(), s->w1078[i], &m2);
            } else {
                func_001FA0D0(&m, 0.0f, 0.0f, 0.5f);
                M m3;
                func_001FA490(&m3, D_007C2DE0);
                func_001F9D70(&m3, &func_001F9D00(&m));
                s->w1078[i] = func_002AF780(inst(), 0x92, &m3, 0, 0);
            }
        }
    } else {
        for (u32 i = 0; i < 2; i++) {
            if (func_002AF860(inst(), s->w1078[i]) == 1) func_002AFC50(inst(), s->w1078[i]);
        }
    }
}
