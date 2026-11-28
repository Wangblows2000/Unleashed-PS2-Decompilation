#include "common.h"
extern "C" f32 func_00274F30(u8* self) {
    f32 r = *(f32*)(self + 4) / *(f32*)self;
    if (r > 1.0f) return 1.0f;
    return r;
}
