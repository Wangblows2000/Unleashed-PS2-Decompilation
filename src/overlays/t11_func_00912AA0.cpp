#include "common.h"
struct O_00912AA0 {
    u8 pad0[0xA84];
    f32 fA84;
    f32 fA88;
    u8 padA8C[0xB14 - 0xA8C];
    f32 fB14;
    f32 fB18;
    u8 padB1C[0xB90 - 0xB1C];
    s32 iB90;
};
extern "C" s32 func_00912AA0(O_00912AA0* s) {
    s32 ok = 1;
    if (s->iB90) {
        if (s->fB18 >= 0.0f) ok = 0;
        return (u8)ok;
    }
    if (s->fB18 > 2.0f + s->fA88) {
        if (s->fB18 - s->fA88 > 0.0f) ok = 0;
    }
    if (s->fB14 > 1.0f + s->fA84) {
        if (s->fB14 - s->fA84 > 0.0f) ok = 0;
    } else if (s->fB14 < s->fA84 - 1.0f) {
        if (s->fB14 - s->fA84 < 0.0f) ok = 0;
    }
    s->fB14 = s->fA84;
    s->fB18 = s->fA88;
    return ok;
}
