#include "common.h"
struct Src {
    int a0, a4, a8, aC, a10;
    f32 f14, f18, f1C;
    int i20;
    f32 f24, f28, f2C, f30;
    f32 f34, f38, f3C, f40;
    f32 m44[4][4];
    f32 m84[2][4];
    f32 fA4, fA8;
    f32 mAC[2][4];
    int iCC, iD0, iD4, iD8;
};
struct Dst {
    char p0[0x160];
    int n160;
    int a0, a4, a8, aC, a10;
    int i178;
    f32 f17C, f180;
    int i184;
    int i188, i18C, i190, i194;
    f32 f198, f19C, f1A0, f1A4;
    char p1A8[8];
    f32 m1B0[4][4];
    f32 m1F0[2][4];
    int i210, i214;
    char p218[8];
    f32 m220[2][4];
    int i240, i244, i248, i24C;
};
extern "C" void func_00106390(void* self, Dst* d, Src* s) {
    d->n160 = 1;
    d->a0 = s->a0;
    d->a4 = s->a4;
    d->a8 = s->a8;
    d->aC = s->aC;
    d->a10 = s->a10;
    d->i178 = (int)s->f14;
    d->f17C = s->f18;
    d->f180 = s->f1C;
    d->i184 = s->i20;
    d->i188 = (int)s->f24;
    d->i18C = (int)s->f28;
    d->i190 = (int)s->f2C;
    d->i194 = (int)s->f30;
    d->f198 = s->f34;
    d->f19C = s->f38;
    d->f1A0 = s->f3C;
    d->f1A4 = s->f40;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) d->m1B0[i][j] = s->m44[i][j];
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 4; j++) d->m1F0[i][j] = s->m84[i][j];
    d->i210 = (int)s->fA4;
    d->i214 = (int)s->fA8;
    for (int i = 0; i < 2; i++)
        for (int j = 0; j < 4; j++) d->m220[i][j] = s->mAC[i][j];
    d->i240 = s->iCC;
    d->i244 = s->iD0;
    d->i248 = s->iD4;
    d->i24C = s->iD8;
}
