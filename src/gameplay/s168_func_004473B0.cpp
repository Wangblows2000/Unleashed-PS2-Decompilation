#include "common.h"
struct S { char pad[0x28]; f32 f28; char pad2[0x70 - 0x2C]; f32 f70; char pad3[0x80 - 0x74]; int f80; };
extern "C" int func_004473B0(S* s) { if (s->f80 == 6) { if (!(s->f70 < 0.0f)) return 0; } else { if (!(s->f70 - s->f28 < 0.0f)) return 0; } return 1; }
