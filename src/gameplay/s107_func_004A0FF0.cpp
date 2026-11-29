#include "common.h"
extern "C" void func_004A3130(void* self, s32 a, s32 b);
extern "C" void func_004CA960();
extern "C" void func_00215B80(s32 a);
extern "C" void* func_00364F90();
extern "C" u8 func_0036CB90(void* a, s32 b);
extern "C" void func_0036CB20(void* a, s32 b, s32 c);
extern "C" void* func_0040E580();
extern "C" void func_0040E670(void* a, s32 b, s32 c);
extern void* D_0087269C;
struct S { void* p0; char pad[0x170 - 4]; u8 b170; u8 b171; char p1[2]; s32 i174; s32 i178; char p2[0x1B4 - 0x17C]; u8 b1b4;
  char p3[0x4A8 - 0x1B5]; u8 b4a8; u8 b4a9; char p4[2]; s32 i4ac; u8 b4b0; char p5[3]; s32 i4b4; };
extern "C" void func_004A0FF0(S* self) {
    s32 i, j;
    self->p0 = D_0087269C;
    self->b170 = 1;
    self->b171 = 0;
    self->i174 = 0;
    self->i178 = 0;
    self->b1b4 = 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 3; j++) {
            func_004A3130(self, i, j);
        }
    }
    self->b4a8 = 0;
    func_004CA960();
    func_00215B80(0);
    self->b4a9 = 0;
    if (func_0036CB90(func_00364F90(), 0x2A) == 1) self->b4a9 = 1;
    func_0036CB20(func_00364F90(), 0x2A, 1);
    func_0040E670(func_0040E580(), 0x2A, 1);
    self->i4ac = 0;
    self->b4b0 = 0;
    self->i4b4 = 0;
}
