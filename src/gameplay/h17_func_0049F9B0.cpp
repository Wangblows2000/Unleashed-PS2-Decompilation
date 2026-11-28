/*
 * func_0049F9B0 -- SLUS_218.46, 0x0049F9B0, 60 bytes. Names are placeholders.
 * Sets self+0x1418 = 1 (byte) and self+0x141C = 0; calls func_000DB420(self+0x1420, a) with a hidden
 * by-value return temporary at sp+0x10; the temporary's vptr (0x0084A2C0) is stored at sp+0x1C.
 * TENTATIVE: meaning of the flag and fields; the temporary's type (vector idiom).
 */
#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(int, int);
extern "C" void func_0049F9B0(char* self, int a) {
    *(u8*)(self + 0x1418) = 1;
    *(s32*)(self + 0x141C) = 0;
    func_000DB420((int)(self + 0x1420), a);
}
