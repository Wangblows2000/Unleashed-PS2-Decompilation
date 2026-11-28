// Returns func_002864C0 of the member at +0x4C when func_00286540 accepts it, otherwise the word at +0x44 of the object pointed to by +0xC.
// Names unknown.
#include "common.h"
extern "C" int func_00286540(void* p);
extern "C" int func_002864C0(void* p);
struct P { u8 p[0x44]; int w44; };
struct O { u8 p0[0xC]; P* p0C; u8 p1[0x3C]; u8 x4C[4]; };
extern "C" int func_00282A30(O* o) {
    if (func_00286540(o->x4C)) return func_002864C0(o->x4C);
    return o->p0C->w44;
}
