#include "common.h"
struct P2 { f32 x, y; };
struct Rec { s32 a; s32 b; f32 c, d, e, f, g, h; P2 p, q, r; f32 o; };
struct Obj { char pad[0x9C4]; Rec r; char tab[4]; };
extern "C" Rec* func_002FABE0(void* t, s32 i);
extern "C" void func_002F9380(Obj* o);
extern "C" void func_002F92D0(Obj* o) {
    o->r = *func_002FABE0(o->tab, 0);
    func_002F9380(o);
}
