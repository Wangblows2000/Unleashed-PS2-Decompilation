#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" void CVector_Destruct();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void* D_0080438C[];
extern "C" s32 D_00804380[];
extern "C" s32 D_00804384[];
extern "C" f32 D_00804388[];
extern "C" void* D_0080439C[];
extern "C" f32 D_00804390[];
extern "C" f32 D_00804394[];
extern "C" f32 D_00804398[];
extern "C" char D_00898690[];
extern "C" char D_008986A0[];
extern "C" void func_0083DE30() {
    D_0080438C[0] = D_0084A2C0;
    D_00804380[0] = 0;
    D_00804384[0] = 0;
    D_00804388[0] = -180.0f;
    func_00539F80(D_00804380, CVector_Destruct, D_00898690);
    D_0080439C[0] = D_0084A2C0;
    D_00804390[0] = 10.0f;
    D_00804394[0] = 10.0f;
    D_00804398[0] = 10.0f;
    func_00539F80(D_00804390, CVector_Destruct, D_008986A0);
}
