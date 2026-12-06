#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct CVector_MORAY {
    f32 x, y, z;
    CVector_MORAY(const CVector_MORAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_MORAY() {}
};
typedef CVector_MORAY V;
struct S {
    u8 p0[0x9E0]; V u9E0; u8 p9F0[0xA50 - 0x9F0]; s32 uA50; u8 pA54[0xC40 - 0xA54]; u8 uC40[0xCA0 - 0xC40];
    V uCA0; u8 pCB0[0xCD0 - 0xCB0]; V uCD0; u8 pCE0[0xD90 - 0xCE0]; V uD90; s32 uDA0; s32 uDA4; f32 uDA8;
};
extern "C" V D_007C2DD0;
extern "C" u8* D_009A32D8[];
extern "C" V func_001F9D00(const void*);
extern "C" V func_00985B10(const V*, const V*);
extern "C" V func_00987960(const V*, const V*);
extern "C" V func_00987970(const V*, f32);
extern "C" V func_00984220(V*, const V*);
extern "C" s32 func_0098D000(S*);
extern "C" f32 func_001F93A0(const V*);
extern "C" f32 Vec3_Normalize(V*);
extern "C" V func_001F7E60();
extern "C" double func_00688688(f32);
extern "C" double func_00688B18(double, double);
extern "C" double func_00688A58(double, double);
extern "C" double func_00688D68(double, double);
extern "C" f32 func_00689188(double);
extern "C" void func_0098AA70(S* s) {
    V pos = func_001F9D00(s->uC40);
    switch (s->uDA4) {
    case 0: {
        V v(D_007C2DD0);
        func_00984220(&v, &func_00985B10(&s->uCA0, &pos));
        s->uDA8 = 40.0f;
        func_00984220(&s->uD90, &v);
        break;
    }
    case 1: {
        s32 t = func_0098D000(s) - s->uDA0;
        V w(D_007C2DD0);
        if (D_009A32D8[s->uA50][t] == 0) {
            func_00984220(&w, &s->uCA0);
        } else {
            func_00984220(&w, &func_00987960(&s->uCA0, &s->uCD0));
        }
        {
            V d = func_00985B10(&w, &s->u9E0);
            d.y = 0.0f;
            if (func_001F93A0(&d) < 4.5f) {
                Vec3_Normalize(&d);
                func_00984220(&w, &func_00987960(&s->u9E0, &func_00987970(&d, 4.5f)));
                w.y = s->uCA0.y;
            }
        }
        V u(D_007C2DD0);
        u.x = (w.x - pos.x) / 1.5f;
        u.z = (w.z - pos.z) / 1.5f;
        f32 g = -func_001F7E60().y; f32 tt = 1.5f;
        double a = func_00688688(w.y - pos.y);
        double b = func_00688B18(0.5, func_00688688(g * (tt * tt)));
        double c = func_00688A58(a, b);
        u.y = func_00689188(func_00688D68(c, func_00688688(1.5f)));
        s->uDA8 = Vec3_Normalize(&u);
        func_00984220(&s->uD90, &u);
        break;
    }
    }
}
