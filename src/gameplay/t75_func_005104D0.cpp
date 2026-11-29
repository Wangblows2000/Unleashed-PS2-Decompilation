#include "common.h"
extern "C" s32 func_005105B0(char* self);
extern "C" s32 func_00510900(char* self);
extern "C" s32 func_00510C10(char* self);
extern "C" s32 func_00510E20(char* self);
extern "C" s32 func_004BF0D0(char* self);
extern "C" bool func_005104D0(char* self) {
    bool r = false;
    if (*(s8*)(self + 0x154) == 3) {
        if (func_005105B0(self)) r = true;
        else *(s8*)(self + 0x154) = 0;
    }
    if (*(s8*)(self + 0x155) == 3) {
        if (func_00510900(self)) r = true;
        else *(s8*)(self + 0x155) = 0;
    }
    if (*(s8*)(self + 0x156) == 3) {
        if (func_00510C10(self)) r = true;
        else *(s8*)(self + 0x156) = 0;
    }
    if (*(s8*)(self + 0x157) == 3) {
        if (func_00510E20(self)) r = true;
        else *(s8*)(self + 0x157) = 0;
    }
    if (*(s8*)(self + 0x158) == 3) {
        if (func_004BF0D0(self)) r = true;
        else *(s8*)(self + 0x158) = 0;
    }
    return r;
}
