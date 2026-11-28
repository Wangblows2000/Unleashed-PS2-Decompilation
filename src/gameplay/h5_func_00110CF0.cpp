/*
 * func_00110CF0 -- SLUS_218.46, 0x00110CF0, 76 bytes. Names are placeholders.
 * If global D_0087F7D8 is zero, call func_0010F310(); then always call func_00110FE0(self, arg).
 * TENTATIVE: parameter types and names; meaning of the global.
 */
#include "common.h"
extern s32 D_0087F7D8[4];
extern "C" void func_0010F310(void);
extern "C" void func_00110FE0(void* self, s32 arg);
extern "C" void func_00110CF0(void* self, s32 arg) {
    if (D_0087F7D8[0] == 0) {
        func_0010F310();
    }
    func_00110FE0(self, arg);
}
