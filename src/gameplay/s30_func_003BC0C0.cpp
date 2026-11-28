#include "common.h"
extern "C" u32 D_00871D18;
struct En { char pad[0xC]; u32 c; };
struct O { u8 b0; u8 b1; char pad[2]; u32 w; char pad2[0x1C]; En* e; };
extern "C" void func_003BC0C0(int, O* o) {
    for (int i = 0; i < D_00871D18; i++) {
        if (i % 2 == 0) {
            o->e[i].c = o->w & 0xFFFFFF00;
        } else {
            o->e[i].c = (o->w & 0xFFFFFF00) | o->b1;
        }
    }
}
