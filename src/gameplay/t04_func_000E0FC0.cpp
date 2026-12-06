#include "common.h"
extern "C" u8 D_00877240[];
extern "C" u8 D_0087C290[];
extern "C" s8 D_00872C60;
extern "C" u8* D_00873C08;
extern "C" const s32 D_00815CA0[];
extern "C" void CTextureSwap_Construct(void*);
extern "C" void CTextureSwap_Destruct(void*);
extern "C" void func_00539F80(void*, void (*)(void*), void*);
extern "C" void func_005095F0(void*, s32*);
extern "C" void func_000D6700(void*);
extern "C" void func_0051F1E0(void*);
extern "C" void func_000E11C0(void*);
struct T { char pad[0x40]; void* f40; s32 f44; void* f48; s32 f4C; char pad2[0xC]; s32 f5C; };
static inline u8* inst() {
    if (D_00873C08 == 0) {
        if (D_00872C60 == 0) {
            CTextureSwap_Construct(D_00877240);
            func_00539F80(D_00877240, CTextureSwap_Destruct, D_0087C290);
            D_00872C60 = 1;
        }
        D_00873C08 = D_00877240;
    }
    return D_00873C08;
}
extern "C" void func_000E0FC0(T* self) {
    if (self->f40) {
        func_000D6700(self->f40);
        self->f40 = 0;
    }
    self->f44 = 0;
    if (self->f48) {
        func_0051F1E0(self->f48);
        self->f48 = 0;
    }
    self->f4C = 0;
    s32 inv = D_00815CA0[0];
    if (self->f5C != *(volatile const s32*)D_00815CA0) {
        func_005095F0(inst(), &self->f5C);
        self->f5C = inv;
    }
    func_000E11C0(self);
}
