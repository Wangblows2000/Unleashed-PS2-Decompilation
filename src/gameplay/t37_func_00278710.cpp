#include "common.h"
extern "C" f32 func_000DB060(void* p);
extern "C" u8 func_00278710(char* self) {
    char* p = *(char**)(self + 0xE8);
    if (p != 0) {
        f32 v = *(f32*)(p + 0x10C);
        u8 r = v >= func_000DB060(p) - 1.0f;
        return r;
    }
    return 0;
}
