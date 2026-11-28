#include "common.h"
extern "C" s8* func_00113E60(void* self, s8* p, s8 c) {
    if (!p) return 0;
    for (; *p != 0; p++) {
        if (*p == c) return p + 1;
    }
    return 0;
}
