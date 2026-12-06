#include "common.h"
extern "C" char D_00877240[];
extern "C" char D_00886A50[];
extern "C" int D_00815CA0[];
extern "C" void* D_00873C08;
extern "C" s8 D_00872C60;
extern "C" void CTextureSwap_Construct(void* a);
extern "C" void CTextureSwap_Destruct(void* a);
extern "C" void func_00539F80(void* a, void* b, void* c);
extern "C" int func_005096A0(void* a, void* b);
extern "C" int func_00343BB0(char* self) {
    void* p;
    void* t;
    if (*(int*)(self + 0x64) != D_00815CA0[0]) {
        if (!D_00873C08) {
            if (!D_00872C60) {
                CTextureSwap_Construct(D_00877240);
                func_00539F80(D_00877240, (void*)CTextureSwap_Destruct, D_00886A50);
                D_00872C60 = 1;
            }
            t = D_00877240;
            D_00873C08 = t;
        }
        p = D_00873C08;
        return func_005096A0(p, self + 0x64);
    }
    return *(int*)(self + 0x60);
}
