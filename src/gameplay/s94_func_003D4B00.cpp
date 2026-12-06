#include "common.h"
struct S94W { char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32 x); virtual void v4(); virtual void v5(); };
struct S94X { char pad[0x24]; s32 f24; char pad2[4]; s32 f2C; };
extern "C" {
void func_000E1670(void* p);
void TMainTask_Construct(void* p);
void func_000D0230(void* p);
void func_00539F80(void* p, void* a, void* b);
void func_000E16E0(); void TMainTask_Destruct(); void func_000D02D0();
}
extern u8 D_00874C40[]; extern u8 D_00877120[]; extern u8 D_00874500[];
extern u8 D_008913A0[]; extern u8 D_008913B0[]; extern u8 D_008913C0[];
extern void* D_00872CC0; extern S94W* D_00872CD8; extern S94X* D_00872C08;
extern s8 D_00872C34; extern s8 D_00872C48; extern s8 D_00872C04;
extern f32 D_008709A8;
#define ACC_C() if (!D_00872CC0) { if (!D_00872C34) { func_000E1670(D_00874C40); func_00539F80(D_00874C40, (void*)func_000E16E0, D_008913B0); D_00872C34 = 1; } D_00872CC0 = D_00874C40; }
#define ACC_W() if (!D_00872CD8) { if (!D_00872C48) { TMainTask_Construct(D_00877120); func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_008913A0); D_00872C48 = 1; } D_00872CD8 = (S94W*)D_00877120; }
#define ACC_X() if (!D_00872C08) { if (!D_00872C04) { func_000D0230(D_00874500); func_00539F80(D_00874500, (void*)func_000D02D0, D_008913C0); D_00872C04 = 1; } D_00872C08 = (S94X*)D_00874500; }
extern "C" { void func_00680470(s32 v); void func_000E52E0(void* p); s32 func_003D4DD0(void* p); }
struct S94A { char pad[8]; s32 f8; s32 fC; };
extern "C" s32 func_003D4B00(S94A* self) {
    s32 r = 0;
    switch (self->f8) {
    case 0:
        func_00680470(0xDEAD0CAB);
        ACC_W();
        func_000E52E0(D_00872CD8);
        self->fC = 2;
        break;
    case 2:
        r = func_003D4DD0(self);
        break;
    }
    return r;
}
