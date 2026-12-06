#include "common.h"
extern "C" void CTextureSwap_Construct(void* p);
extern "C" void func_00539F80(void* p, void* q, void* r);
extern "C" void func_00509500(void* p, void* q, int z);
extern "C" void func_00538EC0(int a);
extern "C" char D_00877240[];
extern "C" char D_005091C0[];
extern "C" char D_0087C290[];
extern "C" int D_00815CA0[];
extern "C" void* D_00873C08;
extern "C" s8 D_00872C60;
extern "C" void func_000E1290(char* self) {
    if (*(int*)(self + 0x58)) {
        if (*(int*)(self + 0x5C) != D_00815CA0[0]) {
            if (!D_00873C08) {
                if (!D_00872C60) {
                    CTextureSwap_Construct(D_00877240);
                    func_00539F80(D_00877240, D_005091C0, D_0087C290);
                    D_00872C60 = 1;
                }
                D_00873C08 = D_00877240;
            }
            func_00509500(D_00873C08, self + 0x5C, 0);
        }
        func_00538EC0(**(int**)(self + 0x58));
    }
}
