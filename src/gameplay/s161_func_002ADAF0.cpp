#include "common.h"
struct S2ADAF0 { char pad[0x134]; f32 a; f32 b; char pad2[0x144 - 0x13C]; u32 st; char pad3[0x1A3 - 0x148]; u8 f0; };
extern "C" bool func_002ADAF0(S2ADAF0* s) {
    if (s->f0 == 1) {
        if (!(s->st - 2 < 2)) {
            if (s->a < 0.4f * s->b) return true;
        }
    }
    return false;
}
