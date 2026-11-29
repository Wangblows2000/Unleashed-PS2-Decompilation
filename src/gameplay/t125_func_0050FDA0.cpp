#include "common.h"
extern "C" s32 D_00815D80[];
extern "C" s32 D_00815D98[];
extern "C" s32 D_00815DB0[];
extern "C" s32 D_00815DC8[];
extern "C" s32 D_00815DF8[];
extern "C" s32 D_00815E10[];
extern "C" s32 D_00815E28[];
extern "C" s32 D_00815E40[];
extern "C" s32 D_00815E58[];
extern "C" s32 D_00815E70[];
extern "C" s32 D_00815E88[];
extern "C" s32 D_00873A0C;
struct Obj {
    char pad[0x9C]; s8 b9C; char pad2[0xAC - 0x9D]; s32 nAC[3];
    char pad3[0x100 - 0xB8]; u8 b100; char pad4[3]; char m104[0x10]; char m114[0x10]; char m124[0x10];
    char pad5[0x6B0 - 0x134]; char m6B0[0x18]; s32 n6C8;
};
extern "C" void* func_004FD360(s32 a, s32 b);
extern "C" s32 func_005142F0(void* p, s32 a);
extern "C" void func_00515110(Obj* o, void* p, s32 a, f32 f);
extern "C" s32 func_006FF170(void* p, s32 n);
extern "C" void func_005145D0(void* p, s32 a, s32 b, s32 c, f32 f);
extern "C" void func_003448A0(s32 a, s32 b, f32 f);
extern "C" s32 func_0050FDA0(Obj* self) {
    void* s = func_004FD360(D_00873A0C, -1);
    if (func_005142F0(self->m6B0, D_00815D80[0]) || func_005142F0(self->m6B0, D_00815D98[0]) ||
        func_005142F0(self->m6B0, D_00815DB0[0]) || func_005142F0(self->m6B0, D_00815DC8[0]) ||
        func_005142F0(self->m6B0, D_00815DF8[0]) || func_005142F0(self->m6B0, D_00815E10[0]) ||
        func_005142F0(self->m6B0, D_00815E28[0]) || func_005142F0(self->m6B0, D_00815E40[0]) ||
        func_005142F0(self->m6B0, D_00815E58[0]) || func_005142F0(self->m6B0, D_00815E70[0]) ||
        func_005142F0(self->m6B0, D_00815E88[0])) {
        s32 a = D_00815D98[0];
        func_00515110(self, self->m104, a, 0.9f);
        s32 b = D_00815DB0[0];
        func_00515110(self, self->m114, b, 0.9f);
        s32 c = D_00815DC8[0];
        func_00515110(self, self->m124, c, 0.9f);
        if (func_006FF170(s, self->b9C)) func_005145D0(self->m6B0, self->n6C8, self->nAC[0], a, 0.9f);
        if (func_006FF170(s, self->b9C + 1)) func_005145D0(self->m6B0, self->n6C8, self->nAC[1], b, 0.9f);
        if (func_006FF170(s, self->b9C + 2)) func_005145D0(self->m6B0, self->n6C8, self->nAC[2], c, 0.9f);
        return 1;
    }
    for (u32 i = 0; i < 3; i++) {
        if (func_006FF170(s, self->b9C + i)) func_003448A0(self->n6C8, self->nAC[i], 1.0f);
        else func_003448A0(self->n6C8, self->nAC[i], 0.0f);
    }
    self->b100 = 1;
    return 0;
}
