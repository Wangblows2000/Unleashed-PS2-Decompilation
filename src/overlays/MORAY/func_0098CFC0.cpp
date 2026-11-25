#include "common.h"
struct T { u8 p0[0xA50]; s32 unkA50; };
extern "C" s32 func_0098CFC0(T* s) {
    s32 r = 0;
    switch (s->unkA50) {
    case 0:
        r = 1;
        break;
    case 1:
        r = 1;
        break;
    case 2:
        r = 2;
        break;
    }
    return r;
}
