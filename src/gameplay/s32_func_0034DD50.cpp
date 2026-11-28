#include "common.h"
struct L32 { s32 w[12]; };
struct O32 { char pad[8]; u16 h8; u8 b0A, b0B, b0C, b0D, b0E; char pad2; u64 q10; char f18[1]; };
extern s32 D_00872C0C;
extern "C" void* func_000E65B0(void*);
extern "C" void func_002C0660(void*, s32);
extern "C" void func_000E3210(L32*);
extern "C" u64 func_000E3200(void);
extern "C" void* func_00420340(void);
extern "C" void func_0067EB10(void*, void*, s32);
extern "C" void func_0034DD50(O32* self) {
    func_002C0660(func_000E65B0(&D_00872C0C), 0x1C);
    L32 l;
    func_000E3210(&l);
    self->h8 = l.w[5];
    self->b0A = l.w[4];
    self->b0B = l.w[3];
    self->b0C = l.w[2];
    self->b0D = l.w[1];
    self->b0E = l.w[0];
    self->q10 = func_000E3200();
    func_0067EB10(self->f18, func_00420340(), 0x546C);
}
