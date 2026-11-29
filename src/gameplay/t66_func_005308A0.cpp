#include "common.h"
struct E5308A0 { char pad[0x56]; s16 h56; char pad58[0x70 - 0x58]; };
struct S5308A0 { s32 f0; E5308A0* p4; };
struct M5308A0 { char pad[4]; u32 f4; char pad8[2]; s16 hA; char padC[0x1C - 0xC]; s32 f1C; char pad20[4]; s32 f24; };
extern "C" void func_0051CAF0(s32 a, s32 b, s32* out);
extern "C" void func_005308A0(S5308A0* self, M5308A0* m) {
    s32 v;
    s32 a = m->f24;
    s32 b = m->f1C;
    switch (m->f4 & 0xE77) {
    case 4:
        func_0051CAF0(a, b, &v);
        break;
    default:
        return;
    }
    switch (self->f0) {
    case 0x400: {
        E5308A0* p = self->p4;
        if (m->hA <= 0) p->h56 = v;
        break;
    }
    case 0x800: {
        s16 i = m->hA;
        E5308A0* p = self->p4;
        if (i < 2) p[i].h56 = v;
        break;
    }
    }
}
