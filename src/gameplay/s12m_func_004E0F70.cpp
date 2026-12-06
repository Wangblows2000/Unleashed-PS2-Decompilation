#include "common.h"
extern "C" void func_002C2510(void* p);
extern "C" void func_002C2570(void* p);
extern "C" void func_000D2F60(void* p);
extern "C" void func_000D2F90(void* p);
extern "C" void MovieManager_Construct(void* p);
extern "C" void MovieManager_Destruct(void* p);
extern "C" void func_00539F80(void* obj, void (*dtor)(void*), void* chain);
extern "C" void func_002C1FC0(void* p, int a, int b);
extern "C" void func_002C4C20(void* p);
extern "C" char* func_000D3110(void* p, int k);
extern "C" void* func_001ED970(void* g);
extern "C" void func_003B5F90(void* p, int a);
extern "C" void func_000D91A0(void* p, int a);
extern "C" void func_0023B930(void* p);
extern "C" void func_0023B9F0(void* p, void* l, int a);
extern "C" void func_0023B8E0(void* p, int f);
extern "C" char* func_00420340();
extern "C" void func_000DCC90(void* p, const char* s);
extern "C" void func_002E4DA0(void* r, void* a, void* b);
extern "C" void func_002E1CD0(void* p, int f);
extern "C" void func_000D2760(void* p, int f);
extern "C" char D_00874A00[];
extern "C" char D_008771D0[];
extern "C" char D_00880E70[];
extern "C" char D_00898880[];
extern "C" char D_00898860[];
extern "C" char D_00898870[];
extern "C" char D_00813E20[];
extern "C" char* D_00873264;
extern "C" s8 D_00872C2C;
extern "C" char* D_00872C64;
extern "C" s8 D_00872C54;
extern "C" char* D_008730B0;
extern "C" s8 D_008730B4;
extern "C" void* D_00872F48;
extern "C" void* D_00872CE8;
extern "C" s32 D_0087C32C[];
extern "C" s32 D_0087C334[];

static inline char* Inst1() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, func_002C2570, D_00898880);
            D_00872C2C = 1;
        }
        D_00873264 = D_00874A00;
    }
    return D_00873264;
}
static inline char* Inst2() {
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(D_008771D0);
            func_00539F80(D_008771D0, func_000D2F90, D_00898860);
            D_00872C54 = 1;
        }
        D_00872C64 = D_008771D0;
    }
    return D_00872C64;
}
static inline char* Inst3() {
    if (!D_008730B0) {
        if (!D_008730B4) {
            MovieManager_Construct(D_00880E70);
            func_00539F80(D_00880E70, MovieManager_Destruct, D_00898870);
            D_008730B4 = 1;
        }
        D_008730B0 = D_00880E70;
    }
    return D_008730B0;
}

struct L4E0F70 { s32 a, b, c; char pad[0x14]; };
struct S4E0F70 { char pad[0x4C]; s32 x4C; s32 x50; s32 x54; char pad2[8]; s32 x60; char pad3[0x3C]; char xA0[4]; };

extern "C" void func_004E0F70(S4E0F70* self, s32 v) {
    char tmp[4];
    char str[0xC];
    L4E0F70 loc;
    func_002C1FC0(*(void**)(Inst1() + 8), 5, 0);
    if (*(void**)(Inst1() + 4)) {
        func_002C4C20(*(void**)(Inst1() + 4));
    }
    *(u32*)(func_000D3110(Inst2(), 2) + 4) |= 1;
    *(u32*)(func_000D3110(Inst2(), 3) + 4) |= 1;
    *(u32*)(func_000D3110(Inst2(), 4) + 4) |= 1;
    *(u32*)(func_000D3110(Inst2(), 5) + 4) |= 1;
    *(u32*)(func_000D3110(Inst2(), 6) + 4) |= 1;
    func_003B5F90(func_001ED970(D_00872F48), 1);
    func_000D91A0(D_00872CE8, 0x3C);
    D_0087C32C[0] = D_0087C334[0];
    func_0023B930(&loc);
    loc.a = 1;
    loc.b = 0x200;
    loc.c = 0x168;
    func_0023B9F0(Inst3(), &loc, self->x54);
    self->x4C = v;
    *(s32*)(func_00420340() + 0x3EA4) = self->x60;
    func_000DCC90(str, D_00813E20);
    func_002E4DA0(tmp, self->xA0, str);
    func_002E1CD0(tmp, -1);
    func_000D2760(str, -1);
    self->x50 = 1;
    func_0023B8E0(&loc, -1);
}
