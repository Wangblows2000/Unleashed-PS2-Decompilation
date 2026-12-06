#include "common.h"
extern "C" u8 D_00877240[];
extern "C" u8* D_00873C08;
extern "C" int D_00873C0C;
extern "C" s8 D_00872C60;
extern "C" const int D_00815CA0[];
extern "C" void CTextureSwap_Construct(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void* func_005096A0(void*, void*);
extern "C" void func_005095F0(void*, void*);
extern "C" void func_00504790(void*);
extern "C" void func_000D6700(int);
extern "C" void CTextureSwap_Destruct();
extern "C" u8 D_0089C080[];
static inline u8* getm() {
    if (!D_00873C08) {
        if (!D_00872C60) {
            CTextureSwap_Construct(D_00877240);
            func_00539F80(D_00877240, (void*)CTextureSwap_Destruct, D_0089C080);
            D_00872C60 = 1;
        }
        D_00873C08 = D_00877240;
    }
    return D_00873C08;
}
struct L { int n; char* base; };
struct O { char pad[0x84]; int f84; int f88; };
extern "C" void func_00514A70(O* t) {
    int s = D_00815CA0[0];
    if (D_00873C0C != *(volatile const int*)&D_00815CA0[0]) {
        L* r = (L*)func_005096A0(getm(), &D_00873C0C);
        for (int i = 0; i < r->n; i++)
            func_00504790(r->base + i * 0x50);
        func_005095F0(getm(), &D_00873C0C);
        D_00873C0C = s;
    }
    if (t->f88) {
        if (t->f88) {
            func_000D6700(t->f88);
            t->f88 = 0;
        }
        t->f84 = 0;
    }
}
