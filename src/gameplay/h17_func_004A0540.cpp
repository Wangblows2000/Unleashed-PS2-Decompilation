/*
 * func_004A0540 -- SLUS_218.46, 0x004A0540, 52 bytes. Names are placeholders.
 * If the byte at self+0x12C8 is nonzero, calls func_00189070(self, self+0x1440); then clears that byte.
 * TENTATIVE: meaning of the flag and of the callee arguments.
 */
#include "common.h"
extern "C" void func_00189070(char* a, char* b);
extern "C" void func_004A0540(char* self) {
    if (*(u8*)(self + 0x12C8) != 0) {
        func_00189070(self, self + 0x1440);
        *(u8*)(self + 0x12C8) = 0;
    }
}
