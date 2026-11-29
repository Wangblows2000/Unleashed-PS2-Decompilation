#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(void*, void*);
struct S_002ADBC0 {
    char pad0[0x118]; s32 p118;
    char pad1[0x130 - 0x11C]; f32 x, y, z, w;
    s32 p140; s32 p144;
    char pad2[0x150 - 0x148]; char v150[0x10]; char v160[0x10]; char v170[0x10]; char v180[0x10]; char v190[0x10];
    u8 b1A0, b1A1, b1A2, b1A3;
};
extern "C" void func_002ADBC0(S_002ADBC0* d, S_002ADBC0* s) {
    d->p118 = s->p118;
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    func_000DB420(d->v150, s->v150);
    func_000DB420(d->v160, s->v160);
    func_000DB420(d->v170, s->v170);
    func_000DB420(d->v180, s->v180);
    d->p140 = s->p140;
    d->p144 = s->p144;
    d->b1A0 = s->b1A0;
    d->b1A1 = s->b1A1;
    d->b1A2 = s->b1A2;
    d->b1A3 = s->b1A3;
    d->w = d->y;
    func_000DB420(d->v190, d->v150);
}
