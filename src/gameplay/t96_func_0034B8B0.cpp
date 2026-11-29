#include "common.h"
extern "C" void func_0034B110(void*, const void*);
struct T {
    s32 f0;
    s32 f4;
    u8 f8;
    u32 fC[3];
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
    f32 f40;
    f32 f44;
    s32 f48;
    u8 f4C;
};
extern "C" void func_0034B8B0(T* p, s32 n, const T* v) {
    while (n != 0) {
        p->f0 = v->f0;
        p->f4 = v->f4;
        p->f8 = v->f8;
        func_0034B110(p->fC, v->fC);
        p->f18 = v->f18;
        p->f1C = v->f1C;
        p->f20 = v->f20;
        p->f24 = v->f24;
        p->f28 = v->f28;
        p->f2C = v->f2C;
        p->f30 = v->f30;
        p->f34 = v->f34;
        p->f38 = v->f38;
        p->f3C = v->f3C;
        p->f40 = v->f40;
        p->f44 = v->f44;
        p->f48 = v->f48;
        p->f4C = v->f4C;
        p++;
        n--;
    }
}
