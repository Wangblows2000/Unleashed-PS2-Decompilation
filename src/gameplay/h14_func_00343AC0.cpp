/*
 * func_00343AC0 -- SLUS_218.46, 0x00343AC0, 36 bytes. Stores arg1 (f32) to self+0x98.
 */
#include "common.h"
extern "C" void func_00343AC0(void* self, f32 v) {
    *(f32*)((u8*)self + 0x98) = v;
}
