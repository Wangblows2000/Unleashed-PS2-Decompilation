#include "common.h"
struct S135Obj { char pad[0x16C]; u8 f16C_0 : 1; };
struct S135Res { u8 f0; char pad[3]; void* f4; };
extern void* D_00872CC0;
extern s8 D_00872C34;
extern S135Res* D_00873264;
extern s8 D_00872C2C;
extern u8 D_00874C40[];
extern u8 D_00874A00[];
extern u8 D_00897C70[];
extern u8 D_00897CA0[];
extern "C" void func_00452070();
extern "C" void func_00451E10(void*);
extern "C" void func_000E1670(void*);
extern "C" void func_000E16E0();
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" s32 func_000E1950(void*, s32);
extern "C" void func_002C4FC0(void*, s32, s32, s32, s32, s32);
extern "C" void func_002C5C30(s32, s32, s32, s32);
extern "C" void func_00451C30(S135Obj* self) {
    if (!self->f16C_0) {
        func_00452070();
        func_00451E10(self);
        if (!D_00872CC0) {
            if (!D_00872C34) {
                func_000E1670(D_00874C40);
                func_00539F80(D_00874C40, (void*)func_000E16E0, D_00897C70);
                D_00872C34 = 1;
            }
            D_00872CC0 = D_00874C40;
        }
        if ((func_000E1950(D_00872CC0, 0) & 7) != 0) {
            if (!D_00873264) {
                if (!D_00872C2C) {
                    func_002C2510(D_00874A00);
                    func_00539F80(D_00874A00, (void*)func_002C2570, D_00897CA0);
                    D_00872C2C = 1;
                }
                D_00873264 = (S135Res*)D_00874A00;
            }
            S135Res* b = D_00873264;
            if (b && b->f0 && b->f4) {
                func_002C4FC0(b->f4, 0x304A9, 0x64, 0, 1, 1);
            }
        } else {
            func_002C5C30(0x304A9, 0x10, 1, 0);
        }
        self->f16C_0 = 1;
    }
}
