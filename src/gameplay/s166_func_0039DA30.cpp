#include "common.h"
struct G { char p[0x28]; f32 f28; };
struct S { char p[0xBA8]; f32 fBA8; };
extern "C" G* D_00872F48;
extern "C" bool func_0039DA30(S* s) {
    if (D_00872F48->f28 < s->fBA8) return true;
    return false;
}
