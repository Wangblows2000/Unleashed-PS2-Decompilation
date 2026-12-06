#include "common.h"
struct B1 { u32 d[4]; };
struct S509 { u32 d[8]; };
extern S509 D_00877240;
extern B1 D_008780E8;
extern S509* D_00873C08;
extern s8 D_00872C60;
extern f32 D_008709A8;
extern f32 D_008709B4;
extern int D_0087C330[];
extern "C" void func_0029E820();
extern "C" void func_000DF570(void*);
extern "C" void func_0029D700(void*);
extern "C" u8 D_008776C0[];
extern "C" u8 D_00877570[];
extern "C" void CTextureSwap_Construct(S509*);
extern "C" void CTextureSwap_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), B1* b);
extern "C" void func_00509740(S509*);
extern "C" void func_000E41F0(int, int);
extern "C" void func_000D9040() {
    D_008709A8 = 1.0f;
    D_008709B4 = 1.0f / (f32)D_0087C330[0];
    func_0029E820();
    func_000DF570(D_008776C0);
    func_0029D700(D_00877570);
    if (!D_00873C08) {
        if (!D_00872C60) {
            CTextureSwap_Construct(&D_00877240);
            func_00539F80(&D_00877240, CTextureSwap_Destruct, &D_008780E8);
            D_00872C60 = 1;
        }
        D_00873C08 = &D_00877240;
    }
    func_00509740(D_00873C08);
    func_000E41F0(0, 0);
}
