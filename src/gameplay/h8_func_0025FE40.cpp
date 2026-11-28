#include "common.h"
extern "C" f32 func_0025FE40(char* self) {
    if (*(s32*)(self + 0x5C) > 0) {
        char** arr = *(char***)(self + 0x40);
        char* e = arr[*(s32*)(self + 0x4C)];
        return *(f32*)(e + 0x34);
    }
    return 1.0f;
}
