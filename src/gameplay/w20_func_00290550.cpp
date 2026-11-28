// Returns 1 when the flag byte at +0 is set, the count at +4 is positive and the vector at +0x20 is not all zero.
// Names unknown.
#include "common.h"
struct O { u8 b0; u8 p[3]; int w4; u8 q[0x20 - 8]; f32 x, y, z; };
extern "C" int func_00290550(O* o) {
    if (o->b0) {
        if (o->w4 > 0) {
            if (o->x != 0.0f || o->y != 0.0f || o->z != 0.0f) return 1;
        }
    }
    return 0;
}
