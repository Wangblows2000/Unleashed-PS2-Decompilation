#include "common.h"
struct T { u8 p0[0xD60]; f32 unkD60; f32 unkD64; };
extern "C" s32 func_00984E10(T* s) {
    s->unkD60 += 0.3f;
    if (s->unkD60 > s->unkD64) {
        s->unkD60 = s->unkD64;
        return 1;
    }
    return 0;
}
