#include "common.h"
struct O { u8 pad[0x2C]; u8 m2C[0x2C4 - 0x2C]; u8 b2C4; u8 pad2[3]; f32 f2C8; s32 i2CC; s16 h2D0; };
extern "C" void func_000FD090(O* o);
extern "C" void NNTexList_Construct(void* p);
extern "C" void func_004BCFF0(O* o, f32 x, f32 y, s32 i);
extern "C" O* func_004BCE70(O* o) {
    func_000FD090(o);
    NNTexList_Construct(o->m2C);
    o->b2C4 = 0;
    o->f2C8 = -104.0f;
    o->i2CC = 0;
    o->h2D0 = 0;
    func_004BCFF0(o, 0.0f, 0.0f, 0);
    func_004BCFF0(o, 1.0f, 0.0f, 1);
    func_004BCFF0(o, 2.0f, 0.0f, 2);
    func_004BCFF0(o, 3.0f, 0.0f, 3);
    func_004BCFF0(o, 0.0f, 1.0f, 4);
    func_004BCFF0(o, 1.0f, 1.0f, 5);
    func_004BCFF0(o, 2.0f, 1.0f, 6);
    func_004BCFF0(o, 3.0f, 1.0f, 7);
    return o;
}
