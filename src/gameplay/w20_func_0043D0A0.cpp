// -O0. Clears the words at +0x30 and +0x60, initialises the member at +0x34 with func_000FD190 and three 16-byte members at +0x64, +0x74 and +0x84 from D_007FA328.
// Names unknown.
#include "common.h"
extern "C" u8 D_007FA328[];
extern "C" void func_000FD190(void* p);
extern "C" void func_00681230(void* d, void* s);
struct O { u8 p[0x30]; int w30; u8 x34[0x2C]; int w60; u8 x64[0x10]; u8 x74[0x10]; u8 x84[0x10]; };
extern "C" void func_0043D0A0(O* o) {
    o->w30 = 0;
    func_000FD190(o->x34);
    o->w60 = 0;
    func_00681230(o->x64, D_007FA328);
    func_00681230(o->x74, D_007FA328);
    func_00681230(o->x84, D_007FA328);
}
