#include "common.h"
extern "C" char* func_002FABE0(char* self, s32 key) {
    s32 i;
    s32 n;
    if (key == 0) {
        return self + 0xC;
    }
    n = *(s32*)(self + 0x4C);
    for (i = 0; i < n; i++) {
        char* e = *(char**)(self + 0x48) + i * 60;
        if (key == *(s32*)e) {
            return e;
        }
    }
    return self + 0xC;
}
