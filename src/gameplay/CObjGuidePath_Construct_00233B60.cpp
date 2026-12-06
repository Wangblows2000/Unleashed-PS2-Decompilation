#include "common.h"
extern "C" u8 D_00850BD0[];
extern "C" u8 D_00850C00[];
struct S5 { u32 d[1]; int f4; u32 e[6]; };
extern S5 D_00877120;
extern S5* D_00872CD8;
extern s8 D_00872C48;
extern int D_00872FD8;
extern u8 D_00880DE0[];
extern "C" void TMainTask_Construct(S5*);
extern "C" void TMainTask_Destruct(void);
extern "C" void func_00539F80(S5*, void (*)(), void*);
extern "C" int func_000E5540(S5*, int);
extern "C" void CObjPathBase_Construct(void* s, int a, int b, int c, int d, int e, int f, f32 g);
inline S5* getS() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, D_00880DE0);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    return D_00872CD8;
}
extern "C" char* CObjGuidePath_Construct(char* s, int a, int b, int c, int d) {
    CObjPathBase_Construct(s, func_000E5540(getS(), 0xB), a, b, c, D_00872FD8, 2, 1.0f);
    *(void**)(s + 0x1C) = D_00850BD0;
    *(void**)(s + 0x48) = D_00850C00;
    *(int*)(s + 0x140) = d;
    return s;
}
/* CObjGuidePath_Construct was func_00233B60 (address 0x00233B60); evidence: analysis/naming/names.csv */
