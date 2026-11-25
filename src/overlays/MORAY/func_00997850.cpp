#include "common.h"
struct T { u8 p0[0x1E0]; s32 unk1E0; };
extern "C" s32 func_00997850(T* s) {
    s->unk1E0 = 2;
    return 1;
}
