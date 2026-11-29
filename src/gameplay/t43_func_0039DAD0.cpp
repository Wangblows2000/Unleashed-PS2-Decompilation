#include "common.h"
extern "C" char D_0087F7B0[];
extern "C" s32 func_0010D300(void*);
extern "C" s32 func_0010D340(void*);
extern "C" bool func_0039DAD0(char* self) {
    if (func_0010D300(D_0087F7B0) || func_0010D340(D_0087F7B0)) return false;
    if (*(f32*)(self + 0xBB8) >= *(f32*)(self + 0xBBC)) return true;
    return false;
}
