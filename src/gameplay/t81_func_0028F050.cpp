#include "common.h"
struct E { u8 p[0x18]; s32 f18; u8 p2[0x144 - 0x1C]; };
struct Bone { u8 p[0x34]; u32 flags; };
struct Kids { s32 l, r; };
struct Sk { u8 p[4]; Bone** bones; u8 p8[4]; Kids* kids; };
struct O { u8 p[4]; E* ents; };
extern "C" void func_0028F050(O* o, s32 i, Sk* s, E* parent) {
    E* e = &o->ents[i];
    u32 f = s->bones[i]->flags;
    if (!(f & 0x400) || !(f & 0x800) || !(f & 2)) e->f18 = 1;
    if (s->kids[i].l >= 0) func_0028F050(o, s->kids[i].l, s, e);
    if (parent && e->f18) parent->f18 = 1;
    if (s->kids[i].r >= 0) func_0028F050(o, s->kids[i].r, s, parent);
}
