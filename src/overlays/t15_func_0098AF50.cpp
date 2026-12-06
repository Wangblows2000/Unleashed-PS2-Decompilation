#include "common.h"
struct CVector_MORAY {
    f32 x, y, z;
    virtual ~CVector_MORAY() {}
};
struct M { u8 b[64]; };
class UnkVirt_0098AF50 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(s32, f32, s32, s32); virtual void v27(); virtual s32 v28();
};
class S : public UnkVirt_0098AF50 {
public:
    u8 p20[0xCC - 0x20]; f32 fCC; u8 pD0[0x4D0 - 0xD0]; M m4D0; u8 p510[0x594 - 0x510]; void* p594;
    u8 p598[0xA60 - 0x598]; s32 wA60; u8 pA64[0x20]; s32 wA84; u8 pA88[0xBEC - 0xA88]; s32 wBEC;
    u8 pBF0[0xDAC - 0xBF0]; s32 wDAC; u8 pDB0[8]; s32 wDB8; s32 wDBC;
};
extern "C" void* D_00873234;
extern "C" s8 D_00874350;
extern "C" u8 D_009A6450[];
extern "C" u8 D_009A6440[];
extern "C" char D_007C2DE0[];
extern "C" s32 D_009A3738[];
extern "C" char D_009A3A68[];
extern "C" f32 func_0098D1F0(S*);
extern "C" void func_001FA490(void*, const void*);
extern "C" s32 func_00681890(s32, const char*);
extern "C" s32 func_0039CCF0(void*, s32, M*, M*);
extern "C" CVector_MORAY func_001F9D00(const M*);
extern "C" void func_001FA0D0(M*, f32, f32, f32);
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_002AF780(void*, s32, M*, s32, s32);
extern "C" s32 func_0098D780(S*, s32, s32, s32);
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
extern "C" void func_0098AF50(S* s) {
    if (s->v28() == 0) return;
    s->v26(0xE, 1.0f, 0, 0);
    s->fCC = func_0098D1F0(s);
    s->wA84 = 0;
    s->wA60 = 0;
    s->wDB8 = 1;
    s->wDBC = 0;
    s->wBEC = 4;
    M m;
    func_001FA490(&m, D_007C2DE0);
    s32 k;
    if (s->p594 == 0 || func_00681890(k = D_009A3738[0], D_009A3A68) == 0 || func_0039CCF0(s->p594, k, &m, &s->m4D0) == 0) {
        func_001FA490(&m, &s->m4D0);
    }
    M m2;
    func_001FA490(&m2, D_007C2DE0);
    func_001FA0D0(&m2, func_001F9D00(&m).x, 7.6f, func_001F9D00(&m).z);
    func_002AF780(inst(), 0x97, &m2, 0, 1);
    if (s->wDAC == 1) {
        func_0098D780(s, 0xB1FAE, 0, -1);
    } else {
        func_0098D780(s, 0xA1FAE, 0, -1);
    }
}
