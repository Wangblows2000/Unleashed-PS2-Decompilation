#include "common.h"
struct S135P { char pad[4]; u16 h; };
struct S135Obj {
    char pad[0xEC];
    void* fEC; void* fF0; void* fF4; S135P* fF8;
};
struct S135Single { char pad[8]; void* f8; };
extern S135Single* D_00873264;
extern s8 D_00872C2C;
extern u8 D_00874A00[];
extern u8 D_00897CF0[];
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_002C1FC0(void*, s32, s32);
extern "C" void CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(void*, s32);
extern "C" void func_00222E30(void*, s32);
extern "C" void func_000FD0C0(void*, s32);
extern "C" void func_000D6BF0(void*);
extern "C" S135Obj* func_00457280(S135Obj* self, s16 flag) {
    if (self) {
        self->fF8->h |= 1;
        if (!D_00873264) {
            if (!D_00872C2C) {
                func_002C2510(D_00874A00);
                func_00539F80(D_00874A00, (void*)func_002C2570, D_00897CF0);
                D_00872C2C = 1;
            }
            D_00873264 = (S135Single*)D_00874A00;
        }
        func_002C1FC0(D_00873264->f8, 9, 0);
        if (&self->fF4) CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(self->fF4, 1);
        if (&self->fF0) CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(self->fF0, 1);
        if (&self->fEC) CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(self->fEC, 1);
        func_00222E30((char*)self + 0xDC, -1);
        func_000FD0C0((char*)self + 0xB0, -1);
        func_000FD0C0((char*)self + 0x84, -1);
        func_000FD0C0((char*)self + 0x58, -1);
        func_000FD0C0((char*)self + 0x2C, -1);
        func_000FD0C0(self, -1);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
