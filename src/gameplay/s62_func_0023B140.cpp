#include "common.h"
extern "C" f32 func_0023B140(u32 x) {
    if (x > 0x200) return 1024.0f;
    if (x > 0x100) return 512.0f;
    if (x > 0x80) return 256.0f;
    if (x > 0x40) return 128.0f;
    if (x > 0x20) return 64.0f;
    if (x > 0x10) return 32.0f;
    if (x > 8) return 16.0f;
    return 8.0f;
}
