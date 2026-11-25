#include "common.h"
struct T { u8 p0[0xC10]; s32 unkC10; };
extern "C" s32 func_0098AA50(T* s) {
    return s->unkC10 + 1;
}
