#include "common.h"
extern "C" char* func_00420340();
static inline s32 lk(s32 i) {
    if (i < 0 || i > 6) return 0;
    return *(s32*)(func_00420340() + i * 4 + 0x3C94);
}
extern "C" s32 func_0036CE50() {
    s32 m = *(s32*)(func_00420340() + 0x369C);
    switch (m) {
    case 0: case 1: case 2: case 3: case 4: case 5: case 6:
        return lk(m);
    case 13:
        return lk(*(s32*)(func_00420340() + 0x35A4));
    }
    return 0;
}
