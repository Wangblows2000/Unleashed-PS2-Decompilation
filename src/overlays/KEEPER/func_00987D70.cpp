#include "common.h"
struct T { u8 p0[0xC8]; f32 unkC8; };
extern "C" u32 func_00987D70(T* s) {
    return (u8)(s->unkC8 <= 0.0f);
}
