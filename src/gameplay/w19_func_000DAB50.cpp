#include "common.h"
struct W19B { u32 d[4]; };
struct W19M { u32 d[8]; };
extern W19M D_00877240;
extern W19B D_0087C220;
extern W19M* D_00873C08;
extern s8 D_00872C60;
extern "C" void CTextureSwap_Construct(W19M* m);
extern "C" void CTextureSwap_Destruct();
extern "C" void func_00539F80(W19M* m, void (*d)(), W19B* b);
extern u32 D_00815CA0[]; extern "C" s32 func_005096A0(W19M* m, u32* h); extern "C" s32 func_00509500(W19M* m, u32* h, s32 a); extern "C" s32 func_0051EDE0(s32 a);
extern "C" s32 func_000DAB50(u8* s) {
    if (*(u32*)(s + 0x10) != D_00815CA0[0]) {
    if (!D_00873C08) {
        if (!D_00872C60) {
            CTextureSwap_Construct(&D_00877240);
            func_00539F80(&D_00877240, CTextureSwap_Destruct, &D_0087C220);
            D_00872C60 = 1;
        }
        D_00873C08 = &D_00877240;
    }
    return func_00509500(D_00873C08, (u32*)(s + 0x10), 0); } return func_0051EDE0(*(s32*)(s + 0xC));
}
