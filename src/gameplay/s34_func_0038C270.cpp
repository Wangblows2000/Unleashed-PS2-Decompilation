#include "common.h"
extern "C" s32 func_00681890(void* a, void* b);
extern "C" void func_0038C270(char* s, void* t) {
    s32 k;
    while ((k = *(s32*)(*(char**)(s + 0x74) + 4)) != 0x25) {
        if (k == 0xE) {
            if (func_00681890(*(char**)(s + 0x74) + 0x10, t) == 0) return;
        }
        *(char**)(s + 0x74) = *(char**)(s + 0x74) + 0x60;
    }
}
