#include "common.h"
extern "C" {
void func_0067ECC8(void*, int, int);
void func_00671C70(int, int, int, int);
void func_004FEAD0(void*);
void func_004FED60(void*);
void func_004FFF90(void*);
void func_004FFE80(void*);
void func_00672800(int);
struct H116 { u16 a[12]; };
struct S116D { char pad[0x30]; H116 h; };
void func_004FE9D0(S116D* s, H116* src) {
    H116* d = &s->h;
    func_0067ECC8(d, 0, 0x430);
    d->a[0] = src->a[0];
    d->a[1] = src->a[1];
    d->a[2] = src->a[2];
    d->a[3] = src->a[3];
    d->a[4] = src->a[4];
    d->a[5] = src->a[5];
    d->a[6] = src->a[6];
    d->a[7] = src->a[7];
    d->a[8] = src->a[8];
    d->a[9] = src->a[9];
    d->a[10] = src->a[10];
    d->a[11] = src->a[11];
    func_00671C70(0, (s16)d->a[0], (s16)d->a[1], (s16)d->a[2]);
    if (d->a[3] == 0) func_004FEAD0(s); else func_004FED60(s);
    func_004FFF90(s);
    func_004FFE80(s);
    func_00672800(0);
}
}
