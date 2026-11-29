#include "common.h"
extern "C" void func_0028CD70(char* s, s32* b) {
    for (s32 i = 0; i < 3; i++) {
        int j = i << 2;
        if (*(s32*)((int)s + j + 0x34) != b[i]) {
            *(s32*)((int)s + j + 0x34) = b[i];
            *(s32*)(s + 8) = 1;
        }
    }
}
