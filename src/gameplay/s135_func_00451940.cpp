#include "common.h"
struct S135Inner { char pad[0x164]; s32 f164; s32 f168; };
struct S135Obj { s32 f0; S135Inner* p; };
extern f32 D_008709B0;
extern f32 D_00870064;
extern void* D_00872C64;
extern s8 D_00872C54;
extern u8 D_008771D0[];
extern u8 D_00897C80[];
extern "C" s32 func_00216E60(void*);
extern "C" void func_00218440(void*, f32);
extern "C" f32 func_0067B168();
extern "C" void func_002184A0(void*, f32, f32, f32);
extern "C" void* func_0047D8A0();
extern "C" s8 func_0047DB70(void*);
extern "C" void func_003400B0(s32);
extern "C" void func_000D2F60(void*);
extern "C" void func_000D2F90();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_000D3120(void*, s32);
extern "C" void func_00451940(S135Obj* self) {
    if (func_00216E60((u8*)self->p + 0x124)) {
        func_00218440((u8*)self->p + 0x124, D_008709B0);
        func_002184A0((u8*)self->p + 0x124, 1.17549435e-38f, D_00870064, func_0067B168());
    }
    if (func_00216E60((u8*)self->p + 0x10C)) {
        if (func_0047DB70(func_0047D8A0()) == 0) {
            func_00218440((u8*)self->p + 0x10C, D_008709B0);
            func_002184A0((u8*)self->p + 0x10C, 1.17549435e-38f, D_00870064, func_0067B168());
        }
    }
    if (func_00216E60((u8*)self->p + 0x13C)) {
        func_00218440((u8*)self->p + 0x13C, D_008709B0);
        func_002184A0((u8*)self->p + 0x13C, 1.17549435e-38f, D_00870064, func_0067B168());
    }
    func_003400B0(self->p->f164);
    func_003400B0(self->p->f168);
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(D_008771D0);
            func_00539F80(D_008771D0, (void*)func_000D2F90, D_00897C80);
            D_00872C54 = 1;
        }
        D_00872C64 = D_008771D0;
    }
    func_000D3120(D_00872C64, 0xB);
}
