// Returns a float chosen by a three-state mode word at +0xA50 (0, 1, 2); 0.0f otherwise.
#include "common.h"
struct Unk_0098D290 {
    u8 unk0[0xA50];
    s32 unkA50;
};
extern "C" f32 func_0098D290(Unk_0098D290* self) {
    f32 r = 0.0f;
    switch (self->unkA50) {
    case 0:
        r = 180.0f;
        break;
    case 1:
        r = 270.0f;
        break;
    case 2:
        r = 360.0f;
        break;
    }
    return r;
}
