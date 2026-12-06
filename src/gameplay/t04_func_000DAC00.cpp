#include "common.h"
extern "C" u8 D_00877240[];
extern "C" u8 D_0087C220[];
extern "C" s8 D_00872C60;
extern "C" u8* D_00873C08;
extern "C" const s32 D_00815CA0[];
extern "C" void CTextureSwap_Construct(void*);
extern "C" void CTextureSwap_Destruct(void*);
extern "C" void func_00539F80(void*, void (*)(void*), void*);
extern "C" s32 func_00509280(void*, s32, s32);
extern "C" void func_000D6700(void*);
struct T { char pad[8]; void* f8; s32 fC; s32 f10; };
static inline u8* inst() {
    if (D_00873C08 == 0) {
        if (D_00872C60 == 0) {
            CTextureSwap_Construct(D_00877240);
            func_00539F80(D_00877240, CTextureSwap_Destruct, D_0087C220);
            D_00872C60 = 1;
        }
        D_00873C08 = D_00877240;
    }
    return D_00873C08;
}
extern "C" void func_000DAC00(T* self) {
    s32 r = func_00509280(inst(), self->fC, 0);
    self->f10 = r;
    if (r != D_00815CA0[0]) {
        if (self->f8) {
            func_000D6700(self->f8);
            self->f8 = 0;
        }
        self->fC = 0;
    }
}
