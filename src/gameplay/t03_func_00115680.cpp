#include "common.h"
extern "C" s32 D_0087F7D4[];
struct E64 { char b[0x40]; };
struct A { s32 f0; s32 f4; E64* f8; s32 fC; char pad[0x10]; E64 x20; E64 arr[12]; };
static inline s32 on() { s32 b = D_0087F7D4[0] != 0; return b; }
extern "C" E64* func_00115680(A* a, s32 n) {
    if (on()) return &a->x20;
    if (n >= a->fC || a->f0 == 0) {
        if (n < 12) return &a->arr[n];
        return &a->x20;
    }
    return &a->f8[n];
}
