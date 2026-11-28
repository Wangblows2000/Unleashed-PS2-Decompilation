#include "common.h"
struct H15Arr4058B0 {
    char pad[0xE0];
    s32 count;
    u8* items;
};
extern "C" u8* func_004058B0(H15Arr4058B0* a0, s32 a1) {
    if (a1 < a0->count) {
        return a0->items + a1 * 80;
    }
    return 0;
}
