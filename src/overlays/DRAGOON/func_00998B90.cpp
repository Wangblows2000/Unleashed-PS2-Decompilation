#include "common.h"
extern "C" s32 func_00680488();
extern "C" s32 func_00998B90(void* s, s32 n) {
    return func_00680488() % n;
}
