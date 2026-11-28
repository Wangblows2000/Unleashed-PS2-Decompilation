#include "common.h"
extern "C" void func_00363760(char* a0, char* a1) {
    for (s32 j = 0; j < 4; j++) {
        for (s32 k = 0; k < 4; k++) {
            *(f32*)(a1 + j * 16 + k * 4) = *(f32*)(a0 + j * 16 + k * 4 + 0x28);
        }
    }
}
