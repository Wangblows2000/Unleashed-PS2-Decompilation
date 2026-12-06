#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct O { char pad[0x10]; int* f10; int f14; };
extern "C" u8 D_00815CA0[];
extern S509 D_00877240;
extern W19B D_00877228;
extern S509* D_00873C08;
extern s8 D_00872C60;
extern "C" void CTextureSwap_Construct(S509*);
extern "C" void CTextureSwap_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" void func_00509500(S509*, int*, int);
extern "C" void* func_005096A0(S509*, int*);
extern "C" void func_005256E0(void*, int);
inline S509* getS() {
    if (!D_00873C08) {
        if (!D_00872C60) {
            CTextureSwap_Construct(&D_00877240);
            func_00539F80(&D_00877240, CTextureSwap_Destruct, &D_00877228);
            D_00872C60 = 1;
        }
        D_00873C08 = &D_00877240;
    }
    return D_00873C08;
}
extern "C" void func_000D2130(O* t, int n) {
    if (t->f14 != *(int*)D_00815CA0) {
        func_00509500(getS(), &t->f14, n);
        func_005256E0(func_005096A0(getS(), &t->f14), n);
    } else if (n < *t->f10) {
        func_005256E0(t->f10, n);
    }
}
