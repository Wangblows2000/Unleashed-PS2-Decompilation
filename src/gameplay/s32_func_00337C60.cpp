#include "common.h"
struct O32 { char pad[0x70]; s32 st; char pad2[0x80 - 0x74]; s32 n; };
extern u8 D_007D52F8[];
extern f32 D_00871AAC;
extern "C" f32 func_002181F0(void*, void*);
extern "C" s32 func_002173B0(void*, void*);
extern "C" void func_002C5C30(s32, s32, s32, s32);
extern "C" void func_00332C20(void*);
extern "C" void func_00337C60(O32* self) {
    if (self->st == 0) {
        if (!(func_002181F0((char*)self + 0x18C, D_007D52F8) < D_00871AAC)) {
            self->st = -1;
            func_002C5C30(0x1C03A9, 0x10, 1, 0);
        }
    }
    if (func_002173B0((char*)self + 0x18C, D_007D52F8)) {
        func_00332C20(self);
        s32* p = &self->n;
        if (*p >= 0) *p = *p + 1;
    }
}
