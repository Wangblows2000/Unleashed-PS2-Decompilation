// near miss: 14/21, original keeps &D_008A4618 in a0 (lui+addiu); MW folds per load
#include "common.h"
struct V3 { f32 x, y, z; };
extern "C" V3 D_008A4618;
struct S {
    char pad0[0x8C];
    s32 m8C;
    s32 m90;
    char pad94[0x10];
    V3 mA4;
};
extern "C" void func_004FA380(S*, s32);
extern "C" void func_004F9350(S* s) {
    func_004FA380(s, 0);
    f32 x = D_008A4618.x;
    s->m90 = 0;
    s->m8C = 0;
    f32 y = D_008A4618.y;
    f32 z = D_008A4618.z;
    s->mA4.x = x;
    s->mA4.y = y;
    s->mA4.z = z;
}
