#include "common.h"
extern "C" s32 func_0038D6F0(void* self, const s8* s) {
    s32 i;
    for (i = 0; s[i] != 0; i++) {
        if (s[i] == '.') return i;
    }
    return i;
}
