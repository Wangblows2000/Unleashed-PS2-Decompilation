#include "common.h"
struct E {
    u32 a0; u32 a4; u8 b8; char pad9[3];
    char sub[0xC];
    f32 f[12];
    u32 a48; u8 b4C; char pad4D[3];
};
extern "C" void func_0034B110(void* d, void* s);
extern "C" E* func_0034AF80(E* first, E* last, E* d) {
    while (first < last) {
        d->a0 = first->a0;
        d->a4 = first->a4;
        d->b8 = first->b8;
        func_0034B110(d->sub, first->sub);
        d->f[0] = first->f[0];
        d->f[1] = first->f[1];
        d->f[2] = first->f[2];
        d->f[3] = first->f[3];
        d->f[4] = first->f[4];
        d->f[5] = first->f[5];
        d->f[6] = first->f[6];
        d->f[7] = first->f[7];
        d->f[8] = first->f[8];
        d->f[9] = first->f[9];
        d->f[10] = first->f[10];
        d->f[11] = first->f[11];
        d->a48 = first->a48;
        d->b4C = first->b4C;
        first++;
        d++;
    }
    return d;
}
