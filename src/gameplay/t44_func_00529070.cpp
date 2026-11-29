#include "common.h"
extern "C" f32 D_0089C748[];
extern "C" f32 D_0089C74C[];
extern "C" f32 D_0089C778[];
extern "C" f32 D_0089C77C[];
extern "C" f32 D_0089C780[];
extern "C" f32 D_0089C784[];
extern "C" f32 D_0089C798[];
extern "C" f32 D_0089C79C[];
extern "C" f32 D_0089C7A0[];
extern "C" f32 D_0089C7A4[];
extern "C" void func_00528C40(void);
extern "C" void func_00529070(f32* p) {
    D_0089C77C[0] = p[0];
    D_0089C784[0] = p[1];
    D_0089C778[0] = p[2];
    D_0089C780[0] = p[3];
    D_0089C79C[0] = D_0089C77C[0] - D_0089C748[0];
    D_0089C7A4[0] = D_0089C784[0] - D_0089C74C[0];
    D_0089C798[0] = D_0089C778[0] - D_0089C748[0];
    D_0089C7A0[0] = D_0089C780[0] - D_0089C74C[0];
    func_00528C40();
}
