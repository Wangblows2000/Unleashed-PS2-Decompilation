#include "common.h"
extern "C" u32 func_002FCD20(u32** pp) {
    u32* p = *pp;
    u32 v = *p;
    *pp = p + 1;
    return ((v & 0x000000FF) << 24) | (((v & 0x0000FF00) << 8) | (((v & 0xFF000000) >> 24) | ((v & 0x00FF0000) >> 8)));
}
