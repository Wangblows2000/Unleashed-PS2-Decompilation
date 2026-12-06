#include "common.h"
static inline u32 swap32(u32 v) {
    return ((v & 0xFF000000) >> 24) | ((v & 0x00FF0000) >> 8) | ((v & 0xFF00) << 8) | ((v & 0xFF) << 24);
}
extern "C" f32 func_002FCD70(u32** s) {
    u32* p = *s;
    u32 v = *p;
    u32 r = swap32(v);
    *s = p + 1;
    return *(f32*)&r;
}
