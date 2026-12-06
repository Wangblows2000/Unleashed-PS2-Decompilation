#include "common.h"
extern "C" void func_001F94C0(void*);
class CVector_PHOENIX {
public:
    f32 x, y, z;
    CVector_PHOENIX() { func_001F94C0(this); }
    virtual ~CVector_PHOENIX() {}
};
struct Q { u8 b[0x40]; };
struct O {
    u8 p0[0x520]; CVector_PHOENIX u520; u8 p1[0xA04 - 0x530]; s32 uA04; u8 p1b[0xA18 - 0xA08]; void* uA18[0xF];
    f32 uA54; f32 uA58; f32 uA5C; f32 uA60; u8 p4[0xA6C - 0xA64]; s32 uA6C; u8 p4b[0xA88 - 0xA70]; s32 uA88;
    u8 p5[0xB00 - 0xA8C]; CVector_PHOENIX uB00; CVector_PHOENIX uB10; u8 p6[0xB50 - 0xB20]; u8 uB50[0x10];
};
extern "C" CVector_PHOENIX D_007C2DD0;
extern "C" f32 fabsf(f32);
extern "C" s32 func_00322280(void*);
extern "C" void func_00322920(void*, void*, s32, f32);
extern "C" f32 func_003228A0(void*);
extern "C" void func_003225D0(void*, f32, Q*);
extern "C" f32 func_003228E0(void*, void*, f32, f32);
extern "C" CVector_PHOENIX func_001F9D00(const Q&);
extern "C" CVector_PHOENIX func_001F9C80(const Q&);
extern "C" CVector_PHOENIX func_00984190(CVector_PHOENIX& a, const CVector_PHOENIX& b);
extern "C" CVector_PHOENIX func_00984D10(const CVector_PHOENIX& a, const CVector_PHOENIX& b);
extern "C" CVector_PHOENIX func_00984D00(const CVector_PHOENIX& a, const CVector_PHOENIX& b);
extern "C" CVector_PHOENIX func_001F93C0(const CVector_PHOENIX& a);
extern "C" CVector_PHOENIX func_00987570(const CVector_PHOENIX& a);
extern "C" void func_001F94D0(CVector_PHOENIX*, f32);
extern "C" f32 func_001F94F0(CVector_PHOENIX*, CVector_PHOENIX*);
extern "C" void func_00987FA0(O* s) {
    s32 flag = 0;
    void* p = s->uA18[s->uA6C];
    if (func_00322280(p)) {
        Q bone;
        CVector_PHOENIX v;
        f32 f = s->uA60 / 2.0f;
        if (s->uA58 == 0.0f) f = -f;
        func_00322920(p, &s->u520, 1, f);
        s->uA54 = func_003228A0(p);
        func_003225D0(p, s->uA54, &bone);
        func_00984190(v, func_001F9D00(bone));
        func_00984190(s->uB00, s->uB10);
        CVector_PHOENIX w = func_001F9C80(bone);
        func_00984190(w, func_001F93C0(w));
        func_001F94D0(&w, s->uA60 / 3.0f);
        if (s->uA04 == 3 || s->uA88 == 0) {
            f32 h = func_003228E0(p, s->uB50, 100.0f, 1.0f);
            f32 diff = h - s->uA54;
            if (h < s->uA54) {
                s->uA58 = 0.0f;
                func_00984190(w, func_00987570(w));
            } else {
                s->uA58 = s->uA5C;
            }
            if (fabsf(diff) < 5.0f) flag = 1;
        } else if (s->uA58 == 0.0f) {
            func_00984190(w, func_00987570(w));
        }
        CVector_PHOENIX u = func_00984D10(v, s->u520);
        if (func_001F94F0(&v, &s->u520) < 12.0f) {
            func_00984190(u, D_007C2DD0);
        } else {
            func_00984190(u, func_001F93C0(u));
        }
        func_00984190(s->uB10, func_00984D00(func_00984D00(w, s->uB00), u));
        func_00984190(s->uB10, func_001F93C0(s->uB10));
        func_001F94D0(&s->uB10, s->uA60);
        if (flag) func_00984190(s->uB10, D_007C2DD0);
    }
}
