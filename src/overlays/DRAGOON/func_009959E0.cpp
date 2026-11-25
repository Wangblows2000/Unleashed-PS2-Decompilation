#include "common.h"
struct U { u8 p0[0xF38]; s32 unkF38; };
struct T { u8 p0[0xE74]; U* unkE74; };
extern "C" s32 func_009959E0(T* s) {
    s->unkE74->unkF38 = 1;
    return 1;
}
