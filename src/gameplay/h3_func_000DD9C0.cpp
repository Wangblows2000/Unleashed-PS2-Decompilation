/*
 * func_000DD9C0 -- SLUS_218.46, 0x000DD9C0, 92 bytes. Names are placeholders.
 * Calls func_000DC000(self+0xD0), func_000FF4B0(self+0xB0), func_00100BC0(self+0xC0), then sets 44 words of self to -1.
 * TENTATIVE: parameter type; meaning of the fields.
 */
#include "common.h"
extern "C" void func_000DC000(void* p);
extern "C" void func_000FF4B0(void* p);
extern "C" void func_00100BC0(void* p);
extern "C" void func_000DD9C0(void* self) {
    func_000DC000((u8*)self + 0xD0);
    func_000FF4B0((u8*)self + 0xB0);
    func_00100BC0((u8*)self + 0xC0);
    for (s32 i = 0; i < 0x2C; i++) {
        ((s32*)self)[i] = -1;
    }
}
