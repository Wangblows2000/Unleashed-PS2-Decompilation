#include "common.h"
struct E { u8 pad[0x30]; f32 f[7]; };
struct S { u8 p0[0xED8]; E* arr; u8 p1[0xFF7 - 0xEDC]; u8 flag; u8 p2[0x1054 - 0xFF8]; u32 idx; s32 state; };
extern "C" s32 func_00985240(S* s) {
    s32 r = 0;
    u32 i = s->idx;
    E e = s->arr[i];
    if (i == 2) {
        if (s->state == -1) {
            s->state = 1;
        } else {
            if (s->state != 7) s->state = -1;
            return -1;
        }
        r = (s32)e.f[1];
    } else if (i < 2) {
        if (s->state == 5) {
            s->state = -1;
            r = -1;
        } else {
            s->state++;
            u8 k = 0;
            if (s->state == 4 && s->flag) k = 2;
            r = (s32)e.f[s->state + k];
        }
    }
    return r;
}
