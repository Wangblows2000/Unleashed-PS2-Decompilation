#include "common.h"
struct T { char pad[0x44]; u32 f44; };
struct S { s32 type; T* t; };
struct O { char pad[0x1C]; S* f1C; char pad2[0x14]; u32 f34; s32 f38; };
extern u8 D_00872DB9;
extern s32 D_0089C930[];
extern "C" void func_0052AF30(O* o);
extern "C" void func_005246B0(O* o);
extern "C" void func_001134C0(O* o) {
    u32* p;
    u32 save;
    S* s = o->f1C;
    switch (s->type) {
    case 0x400: {
        T* t = s->t;
        if (D_00872DB9 == 1) {
            p = &t->f44;
            save = t->f44;
            t->f44 = save & ~0x40;
            D_0089C930[0] = 0;
            o->f38 = 1;
        }
        break;
    }
    }
    if (o->f34 & ~2) func_0052AF30(o);
    else func_005246B0(o);
    if (D_00872DB9 == 1) *p = save;
}
