#include "common.h"
struct T { u8 p0[0xA50]; s32 unkA50; u8 p1[0xDAC - 0xA54]; s32 unkDAC; };
extern "C" s32 func_0098D250(T* s) {
    s32 r = 0;
    if (s->unkDAC != 0) {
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
