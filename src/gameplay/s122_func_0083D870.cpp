#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" s32 D_008723B4; extern "C" s32 D_008723B8; extern "C" s32 D_008723BC;
extern "C" s32 D_00766394[]; extern "C" s32 D_007663B8[]; extern "C" s32 D_007663DC[];
extern "C" char D_00897EF8[]; extern "C" char D_00897F20[]; extern "C" char D_00897F08[];
extern "C" void CVector_Destruct();
extern "C" void func_000FC700();
extern "C" void func_000FC6E0(void*, int*, int*);
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void* D_007FD94C[];
extern "C" f32 D_007FD940[];
extern "C" f32 D_007FD944[];
extern "C" f32 D_007FD948[];
extern "C" void func_0083D870() {
    int a, b;
    D_007FD94C[0] = D_0084A2C0;
    D_007FD940[0] = 10.0f;
    D_007FD944[0] = 10.0f;
    D_007FD948[0] = 10.0f;
    func_00539F80(D_007FD940, CVector_Destruct, D_00897EF8);
    func_000FC6E0(D_00897F20, &a, &b);
    func_00539F80(D_00897F20, func_000FC700, D_00897F08);
    D_00766394[0] = D_008723B4;
    D_007663B8[0] = D_008723B8;
    D_007663DC[0] = D_008723BC;
}
