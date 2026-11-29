#include "common.h"
struct Def { char pad[8]; f32 f8; char pad2[4]; f32 f10; f32 f14; f32 f18; };
struct Out {
    u32 f0;
    int f4;
    int f8;
    f32 fC;
    u8 f10; char p11[3];
    f32 f14;
    f32 f18;
    f32 f1C;
    Def* f20;
    u8 f24; char p25[3];
    f32 f28;
};
struct H { char pad[6]; s16 h6; };
struct Self { char pad[4]; int f4; char pad2[0x140 - 8]; char m140[1]; };
extern "C" int func_00441000(void* p, int a);
extern "C" int func_00440F50(void* p, int a, int b, f32 t);
extern "C" H* func_00441010(void* p, int a);
extern "C" void func_00161880(Self* s, Out* o, int a, int flag, Def* d, f32 t) {
    int r = func_00441000(s->m140, a);
    o->f4 = r;
    o->f8 = func_00440F50(s->m140, r, s->f4, d->f10);
    o->f20 = d;
    o->f18 = d->f10;
    if (d->f14 != -1.0f) {
        o->f1C = d->f14;
    } else {
        o->f1C = (f32)(func_00441010(s->m140, a)->h6 - 1);
    }
    o->fC = o->f18;
    o->f10 = 0;
    if (t >= 0.0f && o->f18 <= t && t <= o->f1C) {
        o->fC = t;
    }
    o->f14 = d->f8;
    if (d->f18 != -1.0f) {
        o->f24 = 1;
        o->f28 = d->f18;
    } else {
        o->f24 = 0;
        o->f28 = 0.0f;
    }
    o->f0 = 0;
    if (flag) o->f0 |= 1;
}
