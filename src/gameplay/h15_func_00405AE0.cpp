#include "common.h"
struct H15Arr405AE0 {
    char pad[0xE0];
    s32 count;
    u8* items;
};
struct H15Own405AE0 {
    s32 idx;
    char pad[0x20];
    H15Arr405AE0* arr;
};
extern "C" u8* func_00405AE0(H15Own405AE0* a0) {
    s32 i = a0->idx;
    if (i < a0->arr->count) {
        return a0->arr->items + i * 80;
    }
    return 0;
}
