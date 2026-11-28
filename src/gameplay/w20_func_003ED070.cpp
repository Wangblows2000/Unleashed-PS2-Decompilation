// One-shot arm: when the flag byte at +5 is clear, stores a halfword at +6, sets the flag, stores 1.5f at +0 and returns 1; otherwise returns 0.
// Names unknown.
#include "common.h"
struct O { f32 f0; u8 b4; u8 b5; s16 h6; };
extern "C" int func_003ED070(O* o, s16 a) {
    if (!o->b5) {
        o->h6 = a;
        o->b5 = 1;
        o->f0 = 1.5f;
        return 1;
    }
    return 0;
}
