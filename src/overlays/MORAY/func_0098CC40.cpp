// Returns a float chosen by a three-state mode word at +0xA50 (0, 1, 2); 0.0f otherwise.
#include "common.h"
struct Unk_0098CC40 {
    u8 unk0[0xA50];
    s32 unkA50;
};
extern "C" f32 func_0098CC40(Unk_0098CC40* self) {
    f32 r = 0.0f;
    switch (self->unkA50) {
    case 0:
        r = 7.0f;
        break;
    case 1:
        r = 7.5f;
        break;
    case 2:
        r = 8.0f;
        break;
    }
    return r;
}
