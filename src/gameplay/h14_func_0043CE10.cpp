/*
 * func_0043CE10 -- SLUS_218.46, 0x0043CE10, 52 bytes. Zeroes word at self+0, calls func_000FD190(self+4).
 */
#include "common.h"
extern "C" void func_000FD190(void* p);
extern "C" void func_0043CE10(void* self) {
    *(s32*)self = 0;
    func_000FD190((u8*)self + 4);
}
