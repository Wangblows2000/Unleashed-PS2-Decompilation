#include "common.h"
extern "C" void func_00267660(void* self, u8* p, s32 c) {
    if (c != 0) {
        s32 b = (*p & 1) != 0;
        if (b) *p = 1;
        else *p = 3;
    } else {
        *p = 0;
    }
}
