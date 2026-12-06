#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" f32 D_00870140;
extern "C" s32 D_00890FF0[];
extern "C" f32 D_00890FF4[];
extern "C" s32 D_00890FF8[];
extern "C" void* D_00890FFC[];
extern "C" s32 D_00891010[];
extern "C" f32 D_00891014[];
extern "C" s32 D_00891018[];
extern "C" void* D_0089101C[];
extern "C" char D_00890FE0[];
extern "C" char D_00891000[];
extern "C" void CVector_Destruct();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void func_0083C8B0() {
    D_00890FFC[0] = D_0084A2C0;
    D_00890FF0[0] = 0;
    D_00890FF4[0] = 1.0f;
    D_00890FF8[0] = 0;
    func_00539F80(D_00890FF0, CVector_Destruct, D_00890FE0);
    D_0089101C[0] = D_0084A2C0;
    D_00891010[0] = 0;
    D_00891014[0] = D_00870140;
    D_00891018[0] = 0;
    func_00539F80(D_00891010, CVector_Destruct, D_00891000);
}
