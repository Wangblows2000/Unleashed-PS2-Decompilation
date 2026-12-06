#include "common.h"
extern "C" void func_001F9760(void*, const void*);
extern "C" void func_001FA490(void*, const void*);
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    CVector_KEEPER(const CVector_KEEPER& o) { func_001F9760(this, &o); }
    virtual ~CVector_KEEPER() {}
};
struct M40 {
    u8 b[0x40];
    M40(const M40& o) { func_001FA490(this, &o); }
    M40& operator=(const M40& o) { func_001FA490(this, &o); return *this; }
};
struct G { s32 a; s32 b; u8 c; };
struct P { u8 p[0x10]; s32 u10; };
struct M594 { char p[0x110]; f32 f110; };
struct O {
    char p0[0x4D0]; M40 u4D0;
    char p1[0x594 - 0x510]; M594* u594;
    char p2[0x994 - 0x598]; s32 u994;
    char p3[0x11A0 - 0x998]; s32 u11A0;
    char p4[0x123C - 0x11A4]; s32 u123C; s32 u1240; s32 p1244; s32 u1248; P* u124C;
};
extern "C" const M40 D_007C2DE0;
extern "C" const CVector_KEEPER D_007C2DD0;
extern "C" s32 func_0039CCB0(void*, s32, void*, void*);
extern "C" CVector_KEEPER func_001F9D00(const M40&);
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern "C" void func_0098DBB0(O*, CVector_KEEPER*, f32);
extern "C" void func_0098DD70(O*, CVector_KEEPER*, f32);
extern "C" void func_0098DEA0(O*, CVector_KEEPER*, f32);
extern "C" void func_0098E3F0(O*, CVector_KEEPER*, f32);
extern "C" void func_0098E670(O*, CVector_KEEPER*, f32);
extern "C" void func_0098E860(O*, CVector_KEEPER*, f32);
extern "C" void func_0098E990(O*, CVector_KEEPER*, f32);
extern "C" void func_0098EC80(O*, CVector_KEEPER*, f32);
extern "C" void func_0098EE10(O*, CVector_KEEPER*, f32);
extern "C" void func_0098F1A0(O*, CVector_KEEPER*, f32);
extern "C" void func_0098F430(O*, CVector_KEEPER*, f32);
extern "C" void func_0098F7D0(O*, CVector_KEEPER*, f32);
extern "C" void func_0098FB50(O*, CVector_KEEPER*, f32);
extern G D_0099DE90[];
extern G D_0099DF0C[];
extern G D_0099DE9C[];
extern G D_0099DEA8[];
extern G D_0099DF24[];
extern G D_0099DF30[];
extern G D_0099DDA0[];
#define PLAY(g, pos) if (g != 0) { if (g->c) func_002C5D30(g->a, pos, 500.0f, 0, 0); else func_002C5C30(g->b, 0, 0, 0); }
extern "C" void func_0098FE20(O* s) {
    if (s->u123C != 0 || s->u1240 != 0) {
        f32 fr = s->u594->f110;
        M40 m(D_007C2DE0);
        s32 a = s->u124C->u10;
        if (s->u594 == 0 || func_0039CCB0(s->u594, a, &m, &s->u4D0) == 0) {
            m = s->u4D0;
        }
        CVector_KEEPER pos = func_001F9D00(m);
        switch (s->u11A0) {
        case 0x13:
            func_0098DBB0(s, &pos, fr);
            break;
        case 0x24:
            if (fr >= 9.0f && s->u1248 == 0) {
                { G* g = D_0099DE90; PLAY(g, &pos); }
                s->u1248++;
            }
            break;
        case 0x25:
            if (fr >= 0.0f && s->u1248 == 0) {
                { CVector_KEEPER t(D_007C2DD0); G* g = D_0099DF0C; PLAY(g, &t); }
                s->u1248++;
            }
            break;
        case 0x26:
            func_0098DD70(s, &pos, fr);
            break;
        case 0x27:
            func_0098DEA0(s, &pos, fr);
            break;
        case 0x28:
            switch (s->u1248) {
            case 0:
                if (fr >= 26.0f) {
                    { G* g = D_0099DE9C; PLAY(g, &pos); }
                    s->u1248++;
                }
                break;
            case 1:
                if (fr >= 50.0f) {
                    { G* g = D_0099DEA8; PLAY(g, &pos); }
                    s->u1248++;
                }
                break;
            }
            break;
        case 0x29:
            func_0098E3F0(s, &pos, fr);
            break;
        case 0x2A:
            if (fr >= 19.0f && s->u1248 == 0) {
                { CVector_KEEPER t(D_007C2DD0); G* g = D_0099DF24; PLAY(g, &t); }
                s->u1248++;
            }
            break;
        case 0x2B:
            func_0098E670(s, &pos, fr);
            break;
        case 0x2C:
            if (fr >= 0.0f && s->u1248 == 0) {
                { CVector_KEEPER t(D_007C2DD0); G* g = D_0099DF30; PLAY(g, &t); }
                s->u1248++;
            }
            break;
        case 0x2D:
            func_0098E860(s, &pos, fr);
            break;
        case 0x2E:
            func_0098E990(s, &pos, fr);
            break;
        case 0x2F:
            func_0098EC80(s, &pos, fr);
            break;
        case 0x30:
            func_0098EE10(s, &pos, fr);
            break;
        case 0x31:
            func_0098F1A0(s, &pos, fr);
            break;
        case 0x32:
            if (fr >= 0.0f && s->u1248 == 0) {
                if (s->u994 < 0) {
                    G* g = D_0099DDA0;
                    s32 r;
                    if (g != 0) {
                        if (g->c) r = func_002C5D30(g->a, &pos, 500.0f, 0, 0);
                        else r = func_002C5C30(g->b, 0, 0, 0);
                    } else {
                        r = -1;
                    }
                    s->u994 = r;
                }
                s->u1248++;
            }
            break;
        case 0x33:
            func_0098F430(s, &pos, fr);
            break;
        case 0x34:
            func_0098F7D0(s, &pos, fr);
            break;
        case 6:
            func_0098FB50(s, &pos, fr);
            break;
        }
    }
}
