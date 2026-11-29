#include "common.h"
struct E42 { char pad[8]; f32 f8; };
struct Ent42 { E42* p; s32 q; };
struct T42 { char pad[8]; Ent42* f8; s32 pad2; s32 f10; f32 f14; char pad3[0xC]; u8 f24; };
extern "C" s32 func_00407450(T42* t) {
    s32 i = t->f10;
    if (i < 0) return 1;
    if (t->f24 == 1) return 0;
    f32 d = t->f8[i].p->f8 - 1.0f;
    if (d < 0.0f) d = 0.0f;
    if (d <= t->f14) return 1;
    return 0;
}
