#include "common.h"
extern "C" u8 D_00850EF0[];
struct W { u32 d[4]; };
struct S5 { u32 d[1]; int f4; u32 e[6]; };
extern S5 D_0087C600;
extern S5* D_00873234;
extern s8 D_00872CEC;
extern "C" void func_002AF3C0(S5*);
extern "C" void func_002AF400(void);
extern "C" void func_00539F80(S5*, void (*)(), void*);
extern "C" void func_002AFD50(S5*, int);
extern "C" void DisplayerBase_Destruct(void*, int);
extern "C" void NeParticle_CPlayEffect_Destruct(void*, int);
extern "C" void TObject_Destruct(void*, int);
extern "C" void func_000D6BF0(void*);
extern u8 D_00880F10[];
inline S5* getS() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(&D_0087C600);
            func_00539F80(&D_0087C600, func_002AF400, D_00880F10);
            D_00872CEC = 1;
        }
        D_00873234 = &D_0087C600;
    }
    return D_00873234;
}
extern "C" char* NepsTask_Destruct(char* s, s16 f) {
    if (s) {
        *(void**)(s + 0x1C) = D_00850EF0;
        if (*(int*)(s + 0x17C)) {
            func_002AFD50(getS(), *(int*)(s + 0x17C));
            *(int*)(s + 0x17C) = 0;
        }
        DisplayerBase_Destruct(s + 0x140, -1);
        NeParticle_CPlayEffect_Destruct(s + 0xD0, -1);
        TObject_Destruct(s, 0);
        if (f > 0) func_000D6BF0(s);
    }
    return s;
}
/* NepsTask_Destruct was func_00242D50 (address 0x00242D50); evidence: analysis/naming/names.csv */
