/*
 * func_00343A90 -- SLUS_218.46, 0x00343A90, 36 bytes. Stores arg1 (u8) to self+0x96.
 */
#include "common.h"
extern "C" void func_00343A90(void* self, u8 v) {
    *((u8*)self + 0x96) = v;
}
