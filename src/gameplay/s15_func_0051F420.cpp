#include "common.h"
struct E { char p[0xC]; f32 c, d, e; int g; f32 f0, f1, f2; char q[4]; f32 s; char r[0x84-0x30]; };
extern E D_0089C190[8];
extern "C" void func_0051F420(int i, f32 x, f32 y, f32 z) {
    if (i < 8) {
        E* p = &D_0089C190[i];
        p->c = x; p->d = y; p->e = z;
        p->f0 = x * p->s;
        p->f1 = y * p->s;
        p->f2 = z * p->s;
    }
}
