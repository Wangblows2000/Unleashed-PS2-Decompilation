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
extern u32 D_00815CA0[]; extern "C" void func_000D6700(void* p); extern "C" void func_000DA370(u8* s, u32 i); extern "C" void func_005095F0(W19M* m, u32* h);
extern "C" void func_000DA210(u8* s) {
    u32 i; for (i = 0; i < *(u32*)(s + 4); i++) func_000DA370(s, i);
    if (!D_00873C08) {
        if (!D_00872C60) {
            CTextureSwap_Construct(&D_00877240);
            func_00539F80(&D_00877240, CTextureSwap_Destruct, &D_0087C220);
            D_00872C60 = 1;
        }
        D_00873C08 = &D_00877240;
    }
    func_005095F0(D_00873C08, (u32*)(s + 0x10)); *(u32*)(s + 0x10) = D_00815CA0[0]; void* p = *(void**)(s + 8); if (p) { func_000D6700(p); *(void**)(s + 8) = 0; } *(u32*)(s + 0xC) = 0; *(u32*)(s + 4) = 0;
}
