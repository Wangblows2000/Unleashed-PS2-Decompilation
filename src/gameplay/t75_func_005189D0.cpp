#include "common.h"
extern "C" f32 D_00816C10[];
extern "C" f32 D_00768BB0[];
extern "C" void func_005189D0(s32 a, f32* s, f32* c) {
    s32 frac = a & 0xF;
    s32 idx = a >> 4;
    s32 i = idx & 0x3FF;
    s32 j = 0x400 - i;
    f32* p = &D_00816C10[i];
    f32* q = &D_00816C10[j];
    f32 sv = *p;
    f32 cv = *q;
    if (frac) {
        f32 t = D_00768BB0[frac];
        sv = sv + t * (p[1] - sv);
        cv = cv + t * (q[-1] - cv);
    }
    switch (idx & 0xC00) {
    case 0xC00: *s = -cv; *c = sv; break;
    case 0: *s = sv; *c = cv; break;
    case 0x400: *s = cv; *c = -sv; break;
    case 0x800: *s = -sv; *c = -cv; break;
    }
}
