#include "common.h"
extern "C" {
void func_000E1670(void* p);
void TMainTask_Construct(void* p);
void func_000D0230(void* p);
void func_00539F80(void* p, void* a, void* b);
void func_000E16E0();void TMainTask_Destruct();void func_000D02D0();
void func_000E1A70(void* p, f32 v);
s32 func_0027B030(void* self, f32 v);
void func_000D9250(void* a, int b);
}
struct S90V { void** vt; };
class S90W { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32 x); };
struct S90X { char pad[0x24]; s32 f24; };
extern u8 D_00874C40[]; extern u8 D_00881290[]; extern u8 D_008812B0[]; extern u8 D_008812D0[];
extern u8 D_00877120[]; extern u8 D_00874500[];
extern void* D_00872CC0;
extern S90W* D_00872CD8;
extern S90X* D_00872C08;
extern s8 D_00872C34;
extern s8 D_00872C48;
extern s8 D_00872C04;
extern f32 D_008709A8;
typedef void (*VF)(void*, f32);
extern "C" s32 func_0027A860(void* self) {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, (void*)func_000E16E0, D_00881290);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    func_000E1A70(D_00872CC0, D_008709A8);
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_008812B0);
            D_00872C48 = 1;
        }
        D_00872CD8 = (S90W*)D_00877120;
    }
    D_00872CD8->v3(D_008709A8);
    if (!D_00872C08) {
        if (!D_00872C04) {
            func_000D0230(D_00874500);
            func_00539F80(D_00874500, (void*)func_000D02D0, D_008812D0);
            D_00872C04 = 1;
        }
        D_00872C08 = (S90X*)D_00874500;
    }
    D_00872C08->f24 = D_00872C08->f24 + 1;
    if ((s8)func_0027B030(self, D_008709A8) >= 2) {
        func_000D9250(*(void**)self, 0xC);
        return 2;
    }
    return 0;
}
