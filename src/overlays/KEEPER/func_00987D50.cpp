#include "common.h"
struct T { u8 p0[0xA9C]; f32 unkA9C; };
extern "C" f32 func_00987D50(T* s) {
    return 3.0f * s->unkA9C;
}
