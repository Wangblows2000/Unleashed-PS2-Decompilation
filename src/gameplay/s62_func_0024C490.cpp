#include "common.h"
struct O { u8 p0[0x408]; u32 f408; u8 p1[0x530]; u32 f93C; };
extern "C" void func_0024C490(O* o, int a, int b) {
    u32 m = o->f93C;
    o->f408 = 0;
    switch (a) {
    case 0: o->f408 |= 1; break;
    case 1: o->f408 |= 4; break;
    case 2: o->f408 |= 0x10; break;
    case 3: o->f408 |= m & 0x15; break;
    }
    switch (b) {
    case 0: o->f408 |= 2; break;
    case 1: o->f408 |= 8; break;
    case 2: o->f408 |= 0x20; break;
    case 3: o->f408 |= m & 0x2A; break;
    }
}
