#include "common.h"
struct FS { char p0[4]; f32 f4; f32 f8; f32 fC; char p10[4]; f32 f14; f32 f18; };
extern "C" void func_0035C120(FS* p) {
    if (p->f14 < p->f4) {
        p->f14 = p->fC - p->f4 * p->f18;
    } else if (p->f14 < p->fC) {
        p->f14 = p->f18 * (p->fC - p->f8);
    }
}
