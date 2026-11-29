#include "common.h"
struct P8 { char pad[8]; f32 v; };
struct El { char pad[8]; f32 v; char pad2[0x90 - 0xC]; };
struct O {
    char pad0[0x230]; u8 b230;
    char pad1[0x27C - 0x231]; P8* p27C;
    char pad2[0x350 - 0x280]; f32 f350;
    char pad3[0x3B4 - 0x354]; u8 b3B4;
    char pad4[0x3C0 - 0x3B5]; u8 b3C0;
    char pad5[0x404 - 0x3C1]; El* arr; s32 n;
};
extern "C" bool func_00299560(O* o) {
    if (o->b3B4 == 0) {
        f32 l = o->b230 ? o->p27C->v : 0.0f;
        return l <= o->f350;
    }
    f32 l = o->b3C0 ? o->arr[o->n - 1].v : 0.0f;
    return l <= o->f350;
}
