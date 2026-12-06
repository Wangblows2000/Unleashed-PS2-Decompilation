#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
struct Snd913E40 { u8 on; u8 p1[3]; void* h; };
struct S913E40 {
    u8 p0[0x4D0];
    u8 u4D0[0x594 - 0x4D0];
    void* u594;
    u8 p598[0x9D4 - 0x598];
    f32 u9D4;
    u8 p9D8[0x9E0 - 0x9D8];
    u8 u9E0[0x10];
    u8 u9F0[0x10];
    u16 uA00;
    u8 pA02[0xA08 - 0xA02];
    s32 uA08;
    u8 pA0C[0xAAC - 0xA0C];
    f32 uAAC;
    u8 pAB0[0xB84 - 0xAB0];
    f32 uB84;
    u8 pB88[0xB94 - 0xB88];
    s32 uB94;
    u8 pB98[0xB9C - 0xB98];
    s32 uB9C;
    u8 pBA0[0xBA8 - 0xBA0];
    f32 uBA8;
    u8 pBAC[0xBB8 - 0xBAC];
    f32 uBB8;
    u8 pBBC[0xD24 - 0xBBC];
    s32 uD24;
    s32 uD28;
};
extern "C" {
extern Snd913E40* D_00873264;
extern s8 D_00873F94;
extern u8 D_009481A0[];
extern u8 D_009488C0[];
extern const f32 D_00943E74[];
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002C5000(void* h, s32 id, s32 a, s32 b);
s32 func_002C5D30(s32 id, void* p, s32 a, s32 b, f32 c);
CVector_ENM_DAY func_001F9D00(void* p);
void func_0039C9E0(void* p, s32 a, s32 b, s32 c, f32 t);
void func_001F94C0(void* p);
}
inline Snd913E40* GetSnd913E40() {
    if (!D_00873264) {
        if (!D_00873F94) {
            func_002C2510(D_009481A0);
            func_00539F80(D_009481A0, (void*)func_002C2570, D_009488C0);
            D_00873F94 = 1;
        }
        D_00873264 = (Snd913E40*)D_009481A0;
    }
    return D_00873264;
}
extern "C" void func_00913E40(S913E40* s) {
    if (s->uD28 != 0x32DAE) {
        s32 h = s->uD24;
        if (h >= 0) {
            Snd913E40* m = GetSnd913E40();
            if (m && m->on && m->h) {
                func_002C5000(m->h, h, -1, -1);
            }
        }
        {
            CVector_ENM_DAY v = func_001F9D00(s->u4D0);
            s->uD24 = func_002C5D30(0x32DAE, &v, 0, 0, 0.0f);
        }
        s->uD28 = 0x32DAE;
    }
    if (s->u594) {
        func_0039C9E0(s->u594, 1, 1, 0, 0.2f);
    }
    s->uB94 = 0;
    s->uB84 = D_00943E74[0];
    s->uBB8 = 15.0f;
    s->uBA8 = 0.02f;
    s->uAAC = 1.0f;
    s->uB94 = 0;
    s->uB9C = 1;
    s->uA00 = 0;
    s->uA08 = 0;
    func_001F94C0(s->u9E0);
    func_001F94C0(s->u9F0);
    s->u9D4 = 0.0f;
}
