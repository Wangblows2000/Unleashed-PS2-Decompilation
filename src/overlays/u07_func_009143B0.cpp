#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
struct Snd9143B0 { u8 on; u8 p1[3]; void* h; };
struct S9143B0 {
    u8 p0[0x4D0];
    u8 u4D0[0x594 - 0x4D0];
    void* u594;
    u8 p598[0x9D4 - 0x598];
    f32 u9D4;
    u8 p9D8[0x9E0 - 0x9D8];
    u8 u9E0[0x10];
    u8 u9F0[0x10];
    u16 uA00;
    u16 uA02;
    u8 pA04[0xA0C - 0xA04];
    u8 uA0C;
    u8 pA0D[0xAAC - 0xA0D];
    f32 uAAC;
    u8 pAB0[0xB84 - 0xAB0];
    f32 uB84;
    u8 pB88[0xB94 - 0xB88];
    s32 uB94;
    s32 uB98;
    s32 uB9C;
    u8 pBA0[0xBA8 - 0xBA0];
    f32 uBA8;
    u8 pBAC[0xBB0 - 0xBAC];
    s32 uBB0;
    u8 uBB4;
    u8 pBB5[0xBB8 - 0xBB5];
    f32 uBB8;
    u8 pBBC[0xD24 - 0xBBC];
    s32 uD24;
    s32 uD28;
};
extern "C" {
extern Snd9143B0* D_00873264;
extern s8 D_00873F94;
extern u8 D_009481A0[];
extern u8 D_009488C0[];
extern const f32 D_00943E70[];
f32 func_0039C0D0(void* p);
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002C5000(void* h, s32 id, s32 a, s32 b);
s32 func_002C5D30(s32 id, void* p, s32 a, s32 b, f32 c);
CVector_ENM_DAY func_001F9D00(void* p);
void func_0039C9E0(void* p, s32 a, s32 b, s32 c, f32 t);
void func_001F94C0(void* p);
}
inline Snd9143B0* GetSnd9143B0() {
    if (!D_00873264) {
        if (!D_00873F94) {
            func_002C2510(D_009481A0);
            func_00539F80(D_009481A0, (void*)func_002C2570, D_009488C0);
            D_00873F94 = 1;
        }
        D_00873264 = (Snd9143B0*)D_009481A0;
    }
    return D_00873264;
}
extern "C" void func_009143B0(S9143B0* s) {
    if (s->uD28 != -1) {
        s32 h = s->uD24;
        if (h >= 0) {
            Snd9143B0* m = GetSnd9143B0();
            if (m && m->on && m->h) {
                func_002C5000(m->h, h, -1, -1);
            }
        }
        s->uD28 = -1;
    }
    s->uA0C = 0;
    u16 n = func_0039C0D0(s->u594) / 5.0f;
    s->uA00 = n;
    s->uA02 = n;
    s->uBB0 = 0;
    s->uBB4 = 0;
    s->uB84 = 1.0f;
    if (s->u594) {
        func_0039C9E0(s->u594, 0, 1, 0, 0.2f);
    }
    s->uB94 = 0;
    s->uB84 = D_00943E70[0];
    s->uBB8 = 15.0f;
    s->uBA8 = 0.02f;
    s->uAAC = 1.0f;
    s->uAAC = 8.0f;
    s->uB9C = 0;
    s->uB98 = 0;
    CVector_ENM_DAY v = func_001F9D00(s->u4D0);
    func_002C5D30(0x92DAE, &v, 0, 0, 500.0f);
}
