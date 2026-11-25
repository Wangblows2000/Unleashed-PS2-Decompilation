#include "common.h"
struct T { u8 p0[0xA50]; s32 unkA50; };
extern "C" f32 func_0098C950(T* s) {
    f32 r = 0.0f;
    switch (s->unkA50) {
    case 0:
        r = 0.6f;
        break;
    case 1:
        r = 0.8f;
        break;
    case 2:
        r = 1.0f;
        break;
    }
    return r;
}
