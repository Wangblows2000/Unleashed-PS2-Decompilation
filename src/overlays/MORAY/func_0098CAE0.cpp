#include "common.h"
struct T { u8 p0[0xA50]; s32 unkA50; u8 p1[0xD08 - 0xA54]; s32 unkD08; };
extern "C" s32 func_0098CAE0(T* s) {
    s32 r = 0;
    if (s->unkD08 == 2) {
        r = 1;
    } else {
        switch (s->unkA50) {
        case 0:
            r = 2;
            break;
        case 1:
            r = 3;
            break;
        case 2:
            r = 5;
            break;
        }
    }
    return r;
}
