// branch pick string arg
// Names unknown.
#include "common.h"
extern "C" u8 D_007F58E0[];
extern "C" u8 D_007F5900[];
extern "C" void func_002173B0(void* p, void* s);
struct O { u8 p0[0x70]; u8 x70[0x38]; int wA8; };
extern "C" void func_003F5470(O* o) {
    if (!o->wA8) func_002173B0(o->x70, D_007F58E0);
    else func_002173B0(o->x70, D_007F5900);
}
