#include "common.h"
extern "C" u16 D_00873330;
extern "C" f32 func_001EC4E0(f32 dt);
struct O { char pad[0x20]; u8 b20; char p2[3]; u32 u24; f32 f28; u32 u2C; f32 f30; };
extern "C" void func_001ECCA0(O* o, f32 dt) {
    if (D_00873330 == 0) {
        if (o->b20) {
            o->u24 = (u32)((f32)o->u24 + dt);
            o->f28 += func_001EC4E0(dt);
        }
        o->u2C = (u32)((f32)o->u2C + dt);
        o->f30 += func_001EC4E0(dt);
    }
}
