#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" u8 D_007C2DD0[];
extern "C" void func_001F9760(void*, void*);
struct Sub { s32 a, b, c, d; f32 x, y, z; void* vt; u8 flag; f32 f24, f28, f2c; s32 x30, x34; };
struct T { s32 z[14]; f32 g, h; Sub s; };
extern "C" T* CVector_Construct9(T* t) {
    t->z[0] = 0; t->z[1] = 0; t->z[2] = 0; t->z[3] = 0; t->z[4] = 0; t->z[5] = 0; t->z[6] = 0;
    t->z[7] = 0; t->z[8] = 0; t->z[9] = 0; t->z[10] = 0; t->z[11] = 0; t->z[12] = 0; t->z[13] = 0;
    t->g = 1.0f;
    t->h = 10.0f;
    Sub* s = &t->s;
    s->a = 0; s->b = 0; s->c = 0; s->d = 0;
    s->vt = D_0084A2C0;
    func_001F9760(&s->x, D_007C2DD0);
    s->flag = 1;
    s->f24 = 0.15f;
    s->f28 = 0.15f;
    s->f2c = 0.03f;
    s->x30 = 0;
    s->x34 = 7;
    return t;
}
/* CVector_Construct9 was func_001D0270 (address 0x001D0270); evidence: analysis/naming/names.csv */
