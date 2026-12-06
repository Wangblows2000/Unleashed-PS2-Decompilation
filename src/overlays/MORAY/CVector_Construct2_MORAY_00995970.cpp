#include "common.h"
extern "C" void func_001F9760(void*, const void*);
extern f32 D_007C2DC0[4];
extern u8 D_0086CAC8[];
extern u8 D_007C2DD0[];
extern "C" u8* CVector_Construct2_MORAY(u8* s) {
    ((f32*)s)[0] = D_007C2DC0[0];
    ((f32*)s)[1] = D_007C2DC0[1];
    ((f32*)s)[2] = D_007C2DC0[2];
    ((f32*)s)[3] = D_007C2DC0[3];
    *(void**)(s + 0x1C) = D_0086CAC8;
    func_001F9760(s + 0x10, D_007C2DD0);
    *(void**)(s + 0x2C) = D_0086CAC8;
    func_001F9760(s + 0x20, D_007C2DD0);
    return s;
}
