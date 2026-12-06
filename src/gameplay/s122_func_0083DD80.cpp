#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" void CVector_Destruct();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void* D_0080431C[];
extern "C" s32 D_00804310[];
extern "C" f32 D_00804314[];
extern "C" s32 D_00804318[];
extern "C" void* D_0080432C[];
extern "C" s32 D_00804320[];
extern "C" s32 D_00804324[];
extern "C" f32 D_00804328[];
extern "C" char D_00898670[];
extern "C" char D_00898680[];
extern "C" void func_0083DD80() {
    D_0080431C[0] = D_0084A2C0;
    D_00804310[0] = 0;
    D_00804314[0] = 1.0f;
    D_00804318[0] = 0;
    func_00539F80(D_00804310, CVector_Destruct, D_00898670);
    D_0080432C[0] = D_0084A2C0;
    D_00804320[0] = 0;
    D_00804324[0] = 0;
    D_00804328[0] = -1.0f;
    func_00539F80(D_00804320, CVector_Destruct, D_00898680);
}
