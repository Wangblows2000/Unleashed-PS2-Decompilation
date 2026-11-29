#include "common.h"
struct S135In { char pad[0xEC]; void* fEC; void* fF0; void* fF4; s32 fF8; };
struct S135Obj { char pad[4]; u8 f4_0 : 2; u8 f4_2 : 1; char pad2[0x103]; S135In* f108; };
extern f32 D_008709B0;
extern f32 D_00870064;
extern void* D_00872C64;
extern s8 D_00872C54;
extern u8 D_00873724;
extern u8 D_008771D0[];
extern u8 D_00897CD0[];
extern "C" void func_0045A8D0(void*);
extern "C" void func_0045A700(void*);
extern "C" void func_00218440(void*, f32);
extern "C" f32 func_0067B168();
extern "C" void func_002184A0(void*, f32, f32, f32);
extern "C" void func_003400B0(s32);
extern "C" void func_0047E520();
extern "C" void func_000D2F60(void*);
extern "C" void func_000D2F90();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_000D3120(void*, s32);
extern "C" void func_000DED30();
extern "C" void func_004578E0(S135Obj* self) {
    func_0045A8D0(self);
    if (self->f108->fEC) {
        func_00218440(self->f108->fEC, D_008709B0);
        func_002184A0(self->f108->fEC, 1.17549435e-38f, D_00870064, func_0067B168());
    }
    if (self->f108->fF0) {
        func_00218440(self->f108->fF0, D_008709B0);
        func_002184A0(self->f108->fF0, 1.17549435e-38f, D_00870064, func_0067B168());
    }
    if (D_00873724) func_0045A700(self);
    if (self->f108->fF4) {
        func_00218440(self->f108->fF4, D_008709B0);
        func_002184A0(self->f108->fF4, 1.17549435e-38f, D_00870064, func_0067B168());
    }
    func_003400B0(self->f108->fF8);
    if (!self->f4_2) func_0047E520();
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(D_008771D0);
            func_00539F80(D_008771D0, (void*)func_000D2F90, D_00897CD0);
            D_00872C54 = 1;
        }
        D_00872C64 = D_008771D0;
    }
    func_000D3120(D_00872C64, 0xB);
    func_000DED30();
}
