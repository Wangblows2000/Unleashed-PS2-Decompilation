#include "common.h"
struct G {
    s32 a0; s16 h4; u8 b6; u8 pad7; s32 w8; s32 wC; char m10[0x2C]; s32 w3C; u8 buf[0x70];
};
extern "C" G D_00897860;
extern "C" char D_00897850[];
extern "C" void func_000FD090(void*);
extern "C" void func_0042DB60();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void func_0083D300() {
    G* p = &D_00897860;
    func_000FD090(D_00897860.m10);
    D_00897860.a0 = 0;
    D_00897860.h4 = -1;
    D_00897860.b6 = 0;
    D_00897860.w8 = 0;
    D_00897860.wC = 0;
    D_00897860.w3C = 0;
    for (u32 i = 0; i < 0x70; i++) {
        p->buf[i] = 0;
    }
    func_00539F80(&D_00897860, func_0042DB60, D_00897850);
}
