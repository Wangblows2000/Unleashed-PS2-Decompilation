#include "common.h"
struct M28 {
    f32 a, b, c, d, e, f;
    M28* p18;
    M28* p1C;
};
extern "C" M28* D_00873168;
extern "C" M28* D_0087316C;
extern "C" f32 func_0067AFC8(f32);
extern "C" f32 func_0067B2A0(f32);
extern "C" void func_0028DB90(f32 deg) {
    f32 r = 0.017453292f * deg;
    f32 cs = func_0067AFC8(r);
    f32 sn = func_0067B2A0(r);
    f32 ns = -1.0f * sn;
    f32 a = D_00873168->a;
    f32 d = D_00873168->d;
    D_0087316C->a = a * cs + D_00873168->b * ns;
    D_0087316C->b = a * sn + D_00873168->b * cs;
    D_0087316C->c = D_00873168->c;
    D_0087316C->d = D_00873168->d * cs + D_00873168->e * ns;
    D_0087316C->e = d * sn + D_00873168->e * cs;
    D_0087316C->f = D_00873168->f;
    if (D_0087316C->p1C) {
        M28* s2 = D_00873168->p1C;
        f32 a2 = s2->a;
        f32 d2 = s2->d;
        D_0087316C->p1C->a = a2 * cs + D_00873168->p1C->b * ns + 0.0f;
        D_0087316C->p1C->b = a2 * sn + D_00873168->p1C->b * cs + 0.0f;
        D_0087316C->p1C->d = D_00873168->p1C->d * cs + D_00873168->p1C->e * ns + 0.0f;
        D_0087316C->p1C->e = d2 * sn + D_00873168->p1C->e * cs + 0.0f;
    }
    if (D_0087316C != D_00873168 && D_0087316C->p18) {
        M28* s = D_00873168->p18;
        M28* t = D_0087316C->p18;
        t->a = s->a;
        t->b = s->b;
        t->c = s->c;
        t->d = s->d;
        t->e = s->e;
        t->f = s->f;
    }
}
