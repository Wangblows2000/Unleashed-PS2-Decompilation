#include "common.h"
struct T { u8 p0[0xA18]; u32 unkA18[0x15]; s32 unkA6C; };
extern "C" u32 func_00987860(T* s) {
    return s->unkA18[s->unkA6C];
}
