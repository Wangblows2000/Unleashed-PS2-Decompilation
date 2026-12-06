#include "common.h"
struct CVector_MORAY {
    f32 x, y, z;
    virtual ~CVector_MORAY() {}
};
struct M { u8 b[64]; };
struct S { u8 p0[0x4D0]; M m4D0; u8 p510[0x594 - 0x510]; void* p594; u8 p598[0xA10 - 0x598]; s32 wA10; u8 pA14[0x10A0 - 0xA14]; s32 w10A0[6]; };
extern "C" void* D_00873234;
extern "C" s8 D_00874350;
extern "C" u8 D_009A6450[];
extern "C" u8 D_009A6440[];
extern "C" char D_007C2DE0[];
extern "C" s32 D_009A6400[];
extern "C" char D_009A3A68[];
extern "C" void func_001FA490(void*, const void*);
extern "C" s32 func_00681890(s32, const char*);
extern "C" s32 func_0039CCF0(void*, s32, M*, M*);
extern "C" CVector_MORAY func_001F9D00(const M*);
extern "C" void func_001FA0B0(M*, const CVector_MORAY*);
extern "C" void func_001FA090(M*, f32, f32, f32);
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_002AF780(void*, s32, M*, s32, s32);
extern "C" void func_0098D780(S*, s32, s32, s32);
extern "C" void func_002AFC50(void*, s32);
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
extern "C" void func_00987EB0(S* s) {
    for (u32 i = 0; i < 5; i++) {
        M m;
        func_001FA490(&m, D_007C2DE0);
        s32 k = D_009A6400[i];
        if (s->p594 == 0 || func_00681890(k, D_009A3A68) == 0 || func_0039CCF0(s->p594, k, &m, &s->m4D0) == 0) {
            func_001FA490(&m, &s->m4D0);
        }
        M m2;
        func_001FA490(&m2, D_007C2DE0);
        func_001FA0B0(&m2, &func_001F9D00(&m));
        func_001FA090(&m2, 5.0f, 5.0f, 5.0f);
        func_002AF780(inst(), 0x14D, &m2, 0, 1);
        func_0098D780(s, 0x171FAE, 0, -1);
    }
    for (u32 i = 0; i < 6; i++) {
        func_002AFC50(inst(), s->w10A0[i]);
    }
    s->wA10 = 0;
}
