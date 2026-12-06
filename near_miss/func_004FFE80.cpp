// near miss: 41/65 (45 with b145), prologue load/compute scheduling order differs
#include "common.h"
struct R4FFE80 {
    char pad0[8];
    u16 m8;
    u16 mA;
    u16 mC;
    u16 mE;
    u16 m10;
    u16 m12;
};
struct S4FFE80 {
    char pad0[0x30];
    R4FFE80 r;
};
extern "C" s64 D_00899DC0[4];
static inline s32 off4FFE80(u32 v) { return (0x800 - (v >> 1)) << 4; }
extern "C" void func_004FFE80(S4FFE80* s) {
    R4FFE80* r = &s->r;
    s32 y0 = off4FFE80(r->mC);
    s32 x1 = off4FFE80(r->m10);
    s32 y1 = off4FFE80(r->m12);
    s32 x0 = off4FFE80(r->mA);
    s32 a, b, c;
    if (r->m12 <= 0x100) {
        if (r->mC <= 0x100) {
            a = y1 + 2;
            b = y0 + 8;
            c = y1 + 4;
        } else {
            a = y1 - 4;
            b = y0;
            c = y1 + 4;
        }
    } else {
        if (r->m8) {
            a = y1;
            c = y1 + 8;
        } else {
            a = y1;
            c = y1;
        }
        b = y0;
    }
    D_00899DC0[0] = (s64)x1 | ((s64)a << 32);
    D_00899DC0[1] = (s64)x1 | ((s64)c << 32);
    D_00899DC0[2] = (s64)x0 | ((s64)b << 32);
    D_00899DC0[3] = (s64)x0 | ((s64)y0 << 32);
}
