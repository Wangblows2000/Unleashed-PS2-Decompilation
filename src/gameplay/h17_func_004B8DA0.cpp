/*
 * func_004B8DA0 -- SLUS_218.46, 0x004B8DA0, 76 bytes. Names are placeholders.
 * Returns 1 only if func_000FD610(self+0x1A0) is nonzero and func_000FD610(self+0x2B8) is nonzero.
 * TENTATIVE: callee meaning and return type.
 */
#include "common.h"
extern "C" s32 func_000FD610(char* p);
extern "C" s32 func_004B8DA0(char* self) {
    if (func_000FD610(self + 0x1A0) != 0) {
        if (func_000FD610(self + 0x2B8) != 0) {
            return 1;
        }
    }
    return 0;
}
