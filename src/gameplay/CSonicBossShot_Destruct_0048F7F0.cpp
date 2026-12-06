#include "common.h"
class UnkVirt_0048F7F0 { public: virtual void v0(); virtual void v1(); };
struct Sub { char b[0x20]; };
struct S {
    char p0[0x1C]; void* v1c; char p1[0x48 - 0x20]; void* v48; char p2[4];
    UnkVirt_0048F7F0 sub50; char p3[0x190 - 0x54];
    Sub m190; Sub m1b0; char p4[0x270 - 0x1D0];
    char m270[0xC]; void* v27c; char p5[0x284 - 0x280]; u8 b284;
};
extern "C" void func_000DA190(void* a);
extern "C" void func_000FAF80(void* a);
extern "C" void DisplayerBase_Destruct(void* a, s32 b);
extern "C" void NNTexList_Destruct(void* a, s32 b);
extern "C" void NNMotionObject_Destruct(void* a, s32 b);
extern "C" void CGameObject3D_Destruct(void* a, s32 b);
extern "C" void func_000D6BF0(void* a);
extern "C" u8 D_0085AC20[];
extern "C" u8 D_0085AC50[];
extern "C" u8 D_0084A2C0[];
extern "C" u8 D_008981B0[];
extern s32 D_0087384C;
extern s8 D_00873848;
extern "C" S* CSonicBossShot_Destruct(S* self, s16 flag) {
    if (self) {
        self->v1c = D_0085AC20;
        self->v48 = D_0085AC50;
        func_000DA190(&self->m190);
        self->sub50.v1();
        if (self->b284) {
            if (D_0087384C > 0) {
                D_0087384C = D_0087384C - 1;
                if (D_0087384C == 0) { func_000FAF80(D_008981B0); D_00873848 = 0; }
                self->b284 = 0;
            }
        }
        if (self->m270) self->v27c = D_0084A2C0;
        DisplayerBase_Destruct(&self->m1b0, -1);
        NNTexList_Destruct(&self->m190, -1);
        NNMotionObject_Destruct(&self->sub50, -1);
        CGameObject3D_Destruct(self, 0);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
/* CSonicBossShot_Destruct was func_0048F7F0 (address 0x0048F7F0); evidence: analysis/naming/names.csv */
