#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" s32 D_00897B20[];
extern "C" s32 D_00897B24[];
extern "C" f32 D_00897B28[];
extern "C" void* D_00897B2C[];
extern "C" s32 D_00897B40[];
extern "C" f32 D_00897B44[];
extern "C" s32 D_00897B48[];
extern "C" void* D_00897B4C[];
extern "C" char D_00897B10[];
extern "C" char D_00897B30[];
extern "C" void CVector_Destruct();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void func_0083D550() {
    D_00897B2C[0] = D_0084A2C0;
    D_00897B20[0] = 0;
    D_00897B24[0] = 0;
    D_00897B28[0] = 1.0f;
    func_00539F80(D_00897B20, CVector_Destruct, D_00897B10);
    D_00897B4C[0] = D_0084A2C0;
    D_00897B40[0] = 0;
    D_00897B44[0] = 1.0f;
    D_00897B48[0] = 0;
    func_00539F80(D_00897B40, CVector_Destruct, D_00897B30);
}
