/*
 * func_00343A60 -- SLUS_218.46, 0x00343A60, 36 bytes. Stores arg1 to self+0xA0.
 */
#include "common.h"
extern "C" void func_00343A60(void* self, void* v) {
    *(void**)((u8*)self + 0xA0) = v;
}
