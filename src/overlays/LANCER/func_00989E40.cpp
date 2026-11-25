#include "common.h"
struct T { u8 p0[0xD04]; s32 unkD04; };
extern "C" s32 func_00989E40(T* s) {
    s->unkD04 = 0;
    return 1;
}
