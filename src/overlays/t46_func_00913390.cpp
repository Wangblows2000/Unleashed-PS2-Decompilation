#include "common.h"
struct CVector_ENM_DAY {
    f32 x, y, z;
    CVector_ENM_DAY();
    virtual ~CVector_ENM_DAY() {}
};
extern "C" void func_001F94C0(CVector_ENM_DAY* d);
inline CVector_ENM_DAY::CVector_ENM_DAY() { func_001F94C0(this); }
struct E { s32 a; s32 b; f32 c; };
struct S {
    u8 p0[4]; u16 u4;
    u8 p1[0x9A0 - 6]; s32 u9A0;
    u8 p2[0xA88 - 0x9A4]; f32 uA88; void* uA8C;
    u8 p3[0xD40 - 0xA90]; s32 uD40; E* uD44;
};
extern "C" f32 fabsf(f32);
extern "C" void func_00238560(void* a, CVector_ENM_DAY* v, f32 f);
extern "C" CVector_ENM_DAY func_00912E50(S* s);
extern "C" f32 func_00238880(void* a, const CVector_ENM_DAY& v, f32 f, f32 g);
extern "C" void func_002384D0(void* a, f32 f);
extern "C" f32 func_00238390(void* a);
extern "C" void func_009166E0(S* s, s32 n);
extern "C" void func_00913390(S* s) {
    CVector_ENM_DAY v;
    func_00238560(s->uA8C, &v, 0.0f);
    f32 lim = (s->u9A0 >= 0) ? s->uD44[s->u9A0].c : 1.0f;
    f32 t = func_00238880(s->uA8C, func_00912E50(s), 30.0f, 1.0f);
    func_002384D0(s->uA8C, t);
    if (t > lim) {
        s32 best = -1;
        f32 m = 1000000;
        s32 cur = (s32)t;
        for (s32 j = 0; j < s->uD40; j++) {
            E* e = &s->uD44[j];
            if (e->a == 0) continue;
            if ((f32)cur < e->c) continue;
            if (m <= e->c) continue;
            if (e->b != 1) continue;
            m = e->c;
            best = j;
        }
        f32 d;
        if (best < 0 && (d = fabsf(s->uA88), t + d < func_00238390(s->uA8C))) {
            for (s32 k = 0; k < s->uD40; k++) {
                E* e = &s->uD44[k];
                if ((f32)cur <= e->c) continue;
                if (e->b != 1) e->a = 0;
            }
            func_009166E0(s, 2);
            s->uD44[s->u9A0].a = 0;
        } else {
            s->u4 |= 1;
        }
    }
}
