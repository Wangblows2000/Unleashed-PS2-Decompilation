#include "common.h"
struct T { u8 p0[0xC10]; s32 unkC10; };
extern "C" s32 func_00988E10(T* s) {
    s32 r = 0;
    switch (s->unkC10) {
    case 0:
        r = 360;
        break;
    case 1:
        r = 360;
        break;
    case 2:
        r = 360;
        break;
    }
    return r;
}
