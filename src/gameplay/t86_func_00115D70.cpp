#include "common.h"
struct E115D70 { s16 id; u16 flags; };
struct S115D70 { char pad[0x10]; s32 count; char pad14[0xC]; E115D70 e[32]; s32 arr[8]; };
struct R115D70 { char pad[0x1E4]; s32 w1E4; };
extern "C" s32 D_0087F7D4[];
extern "C" void* D_00872CE8;
extern "C" R115D70* func_000EFED0(void*);
extern "C" s32 func_00115D70(S115D70* s, s32 idx, s32 base, u16 mask) {
    s32 b = D_0087F7D4[0] != 0;
    if (b) {
        if (func_000EFED0(D_00872CE8)->w1E4 == 0) return 1;
    }
    if (s->arr[idx] != 0) return 0;
    s16 k;
    if (idx == 8) k = 0x12;
    else k = idx;
    s16 key = base + k * 100;
    for (s32 i = 0; i < s->count; i++) {
        char* q = (char*)s + i * 4;
        if (*(s16*)(q + 0x20) == key) {
            if (mask == 0) return 1;
            u16* f = (u16*)(q + 0x22);
            if (*f & mask) {
                *f &= ~mask;
                return 1;
            }
            return 0;
        }
    }
    return 0;
}
