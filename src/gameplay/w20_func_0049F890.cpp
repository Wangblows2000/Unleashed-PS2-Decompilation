// Stores a float at +0x12D0, re-initialises the member at +0x12E0 and passes it the float scaled by a constant and converted to int.
// Names unknown.
#include "common.h"
extern "C" f32 D_00870424;
extern "C" u8 D_007C2DE0[];
extern "C" void func_001FA490(void* p, void* q);
extern "C" void func_001F9F50(void* p, int v);
struct O { u8 p[0x12D0]; f32 f12D0; u8 q[0x12E0 - 0x12D4]; u8 x12E0[0x10]; };
extern "C" void func_0049F890(O* o, f32 f) {
    o->f12D0 = f;
    func_001FA490(o->x12E0, D_007C2DE0);
    func_001F9F50(o->x12E0, (int)(D_00870424 * f));
}
