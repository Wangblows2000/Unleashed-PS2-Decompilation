#include "common.h"
struct V3 { f32 x, y, z; V3() {} V3(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} };
struct CVector_RAYBIRD {
    f32 x, y, z;
    CVector_RAYBIRD(const V3& v);
    virtual ~CVector_RAYBIRD() {}
};
extern "C" void func_00517E30(CVector_RAYBIRD*, const V3*);
inline CVector_RAYBIRD::CVector_RAYBIRD(const V3& v) { func_00517E30(this, &v); }
struct Mat { u8 b[0x40]; Mat(const Mat& o); };
extern "C" void func_001FA490(Mat*, const Mat*);
inline Mat::Mat(const Mat& o) { func_001FA490(this, &o); }
struct Item { u8 p[0x240]; Mat m; };
struct Arr {
    Item** p; u32 n;
    bool ok(u32 i) { bool r = false; if (p != 0 && i < n) r = true; return r; }
    Item* at(u32 i) { return ok(i) ? p[i] : 0; }
};
struct G2 { u8 p[0xD0]; u8 v[0x10]; };
extern "C" G2* D_00872F48;
extern "C" V3 D_0098D0C0[];
extern "C" void* D_00873260;
struct S {
    u8 p0[0x9A0]; s32 w9A0; u8 p1[0x9AC - 0x9A4]; f32 f9AC; u8 p2[0x9B4 - 0x9B0]; f32 f9B4; f32 f9B8;
    u8 p3[0xAB4 - 0x9BC]; s32 wAB4; f32 fAB8; u8 p4[0xAC8 - 0xABC]; u8 uAC8[0xAD4 - 0xAC8]; Arr aAD4; u8 p5[0xAFC - 0xADC]; s32 wAFC;
    u8 p6[0xBB0 - 0xB00]; u8 uBB0[0x10]; u8 p7[0xBD0 - 0xBC0]; f32 fBD0; f32 fBD4; f32 fBD8; u8 p8[0xBF0 - 0xBDC]; V3 vBF0;
    u8 p9[0xC10 - 0xBFC]; s32 wC10; u8 pa[0xC70 - 0xC14]; s32 wC70;
};
extern "C" f32 fabsf(f32);
extern "C" s32 func_00986A00(S*, f32, f32);
extern "C" void func_001F9D70(Mat*, const void*);
extern "C" CVector_RAYBIRD func_001F9D00(const Mat*);
extern "C" void func_0048C370(Item*, Mat*, f32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern "C" CVector_RAYBIRD func_009861C0(const void*, const void*);
extern "C" CVector_RAYBIRD func_00986280(S*, const void*);
extern "C" f32 func_001EC4E0(f32);
extern "C" s32 func_0048D910(void*);
extern "C" void func_0048D2E0(void*, s32, s32, s32, f32);
extern "C" s32 func_00680488();
extern "C" void func_002C1A00(void*, s32, s32);
extern "C" void func_00986960(S*);
inline s32 Even(s32 r) { switch (r % 2) { case 0: return 1; } return 0; }
extern "C" void func_00988920(S* s) {
    switch (s->w9A0) {
    case 0:
        if (func_00986A00(s, 10.0f, 0.2f)) {
            for (u32 i = 0; i < s->aAD4.n; i++) {
                Mat m(s->aAD4.at(i)->m);
                func_001F9D70(&m, &CVector_RAYBIRD(D_0098D0C0[i]));
                func_0048C370(s->aAD4.at(i), &m, 1.0f, 1);
            }
            s->wAB4 = 1;
            if (s->wC10 != 0) {
                func_002C5C30(0x1720A9, 0, 0, 0);
                s->wC10 = 0;
            }
            s->f9B4 = 0.0f;
            s->f9B8 = 3.0f;
            s->w9A0++;
        }
        break;
    case 1:
        if (s->f9B4 < s->f9B8) {
            CVector_RAYBIRD r = func_00986280(s, &func_009861C0(D_00872F48->v, s->uBB0));
            f32 c;
            f32 t;
            f32 df;
            f32 d;
            c = s->fBD0;
            t = r.x;
            df = fabsf(c - t);
            d = s->f9AC;
            if (df <= d) {
                s->fBD0 = t;
            } else if (c > t) {
                s->fBD0 = c - d;
            } else {
                s->fBD0 = c + d;
            }
            s->f9B4 += func_001EC4E0(s->fAB8);
        } else {
            for (u32 i = 0; i < s->aAD4.n; i++) {
                Mat m(s->aAD4.at(i)->m);
                CVector_RAYBIRD t = func_001F9D00(&m);
                t.z = 8.0f;
                func_001F9D70(&m, &t);
                func_0048C370(s->aAD4.at(i), &m, 1.0f, 1);
            }
            s->w9A0++;
        }
        break;
    case 2:
        if (!func_0048D910(s->uAC8)) {
            if (s->wC70 == 2) {
                func_0048D2E0(s->uAC8, 3, 0, 1, 1.0f);
                func_002C1A00(D_00873260, 5, Even(func_00680488()));
            }
            s->w9A0++;
        }
        break;
    case 3: {
        s32 b = ~s->wAFC != 0;
        if (!b) func_00986960(s);
        break;
    }
    }
    s->vBF0 = V3(s->fBD0, 0.0f, s->fBD8);
}
