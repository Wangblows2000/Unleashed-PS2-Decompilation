#include "common.h"
extern "C" s32 func_00216E60(u8* p);
extern "C" s32 func_003B04A0(u8* self);
extern "C" void func_003B0530(u8* self);
extern "C" void func_003B03D0(u8* self);
extern "C" void func_003B0370(u8* self) {
    if (func_00216E60(self + 0x2C0)) {
        if (func_003B04A0(self)) {
            func_003B0530(self);
        } else {
            func_003B03D0(self);
        }
    }
}
