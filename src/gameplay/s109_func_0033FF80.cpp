#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct V { u32 n; char* p; };
extern S509 D_00877240;
extern W19B D_00886A50;
extern S509* D_00873C08;
extern s8 D_00872C60;
extern "C" s32 D_00815CA0[];
extern "C" V* func_00343BB0(void*);
extern "C" void func_00504790(void*);
extern "C" void CTextureSwap_Construct(S509*);
extern "C" void CTextureSwap_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" void func_005095F0(S509*, void*);
extern "C" void func_0033FF80(char* t) {
    V* v = func_00343BB0(t);
    if (v) {
        for (u32 i = 0; i < v->n; i++) func_00504790(v->p + i * 0x50);
    }
    if (*(s32*)(t + 0x64) != D_00815CA0[0]) {
        S509* r;
        S509* a;
        if (!D_00873C08) {
            if (!D_00872C60) {
                CTextureSwap_Construct(&D_00877240);
                func_00539F80(&D_00877240, CTextureSwap_Destruct, &D_00886A50);
                D_00872C60 = 1;
            }
            a = &D_00877240;
            D_00873C08 = a;
        }
        r = D_00873C08;
        func_005095F0(r, t + 0x64);
        *(s32*)(t + 0x64) = D_00815CA0[0];
    }
}
