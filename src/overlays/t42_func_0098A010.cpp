#include "common.h"
struct CVector_MORAY {
    f32 x, y, z;
    CVector_MORAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_MORAY() {}
};
struct M { u8 b[64]; };
class UnkVirt_0098A010 {
public:
    u8 p0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(s32, s32, s32, f32); virtual void v27(); virtual s32 v28();
    u8 p20[0x4D0 - 0x20]; M u4D0; u8 p510[0x594 - 0x510]; void* u594;
    u8 p598[0xA6C - 0x598]; f32 uA6C; u8 pA70[0xA78 - 0xA70]; s32 uA78; u8 pA7C[0xA84 - 0xA7C]; f32 uA84; u8 pA88[0xBEC - 0xA88]; s32 uBEC;
    u8 pBF0[0xCD0 - 0xBF0]; u8 uCD0[0x2C]; s32 uCFC; u8 pD00[0xDA4 - 0xD00]; s32 uDA4;
    u8 pDA8[0x106C - 0xDA8]; s32 u106C;
};
extern "C" s32 func_00680488();
extern "C" CVector_MORAY func_00984220(void*, const CVector_MORAY*);
extern "C" M func_001FA2C0(s32);
extern "C" void func_001F94E0(void*, const M*);
extern "C" s32 func_00681890(s32, const char*);
extern "C" s32 func_0039CCF0(void*, s32, M*, M*);
extern "C" void func_001FA490(M*, const void*);
extern "C" void func_001FA0D0(M*, f32, f32, f32);
extern "C" void func_001F9EC0(M*, s32);
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" s32 func_002AF780(void*, s32, void*, s32, s32);
extern "C" void func_002AFA30(void*, s32, M*);
extern "C" void func_002AFC50(void*, s32);
extern "C" f32 func_0098CE20(void*);
extern "C" s32 func_0098A9E0(void*);
extern "C" s32 D_009A3790[];
extern "C" char D_009A3A68[];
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
extern "C" void func_0098A010(UnkVirt_0098A010* s) {
    M q;
    s32 k;
    if (s->u594 == 0 || func_00681890(k = D_009A3790[0], D_009A3A68) == 0 || func_0039CCF0(s->u594, k, &q, &s->u4D0) == 0) {
        func_001FA490(&q, &s->u4D0);
    }
    func_001FA0D0(&q, 0.0f, 0.0f, 2.0f);
    func_001F9EC0(&q, 0x3FFF);
    func_002AFA30(inst(), s->u106C, &q);
    if (s->uA84 < func_0098CE20(s)) return;
    f32 h = 3.0f + (f32)(func_00680488() % 10) / 10.0f;
    f32 ang = (f32)(func_00680488() % 360);
    func_00984220(s->uCD0, &CVector_MORAY(0.0f, 0.0f, h));
    func_001F94E0(s->uCD0, &func_001FA2C0((s32)(182.04443f * ang)));
    s32 r = func_0098A9E0(s);
    s->uDA4 = r;
    switch (r) {
    case 0:
        s->v26(10, 0, 0, 0.2f);
        s->uA78 = 1;
        s->uA6C = 2.0f;
        break;
    case 1:
        s->v26(4, 0, 0, 1.0f);
        break;
    }
    s->uA84 = 0.0f;
    s->uBEC = 3;
    func_002AFC50(inst(), s->u106C);
}
