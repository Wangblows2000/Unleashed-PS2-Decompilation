#include "common.h"
extern "C" s32 func_0050FDA0(char* self);
extern "C" s32 func_00510050(char* self);
extern "C" s32 func_005102A0(char* self);
extern "C" s32 func_00510400(char* self);
extern "C" bool func_0050FCC0(char* self) {
    bool r = false;
    if (*(s8*)(self + 0x154) == 1) {
        if (func_0050FDA0(self)) r = true;
        else *(s8*)(self + 0x154) = 2;
    }
    if (*(s8*)(self + 0x155) == 1) {
        if (func_00510050(self)) r = true;
        else *(s8*)(self + 0x155) = 2;
    }
    if (*(s8*)(self + 0x156) == 1) {
        if (func_005102A0(self)) r = true;
        else *(s8*)(self + 0x156) = 2;
    }
    if (*(s8*)(self + 0x157) == 1) {
        if (func_00510400(self)) r = true;
        else *(s8*)(self + 0x157) = 2;
    }
    return r;
}
