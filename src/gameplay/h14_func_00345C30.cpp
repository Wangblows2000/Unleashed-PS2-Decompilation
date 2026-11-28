/*
 * func_00345C30 -- SLUS_218.46, 0x00345C30, 52 bytes. Calls func_002FB720(self+0x20, arg1).
 */
#include "common.h"
extern "C" void func_002FB720(void* self, void* v);
extern "C" void func_00345C30(void* self, void* v) {
    func_002FB720((u8*)self + 0x20, v);
}
