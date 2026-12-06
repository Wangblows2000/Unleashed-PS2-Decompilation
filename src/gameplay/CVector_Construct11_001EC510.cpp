#include "common.h"
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void CMessageManager_Construct(void*);
extern "C" void CMessageManager_Destruct();
extern "C" void func_000E1670(void*);
extern "C" void func_000E16E0();
extern "C" void func_000E1750(void*);
extern "C" void func_001FA490(void*, const void*);
extern "C" void func_001F94C0(void*);
extern "C" void func_001EC880(void*);
extern "C" void CSystemActor_CreateForOwner(void*);
extern "C" s8 D_00872D50;
extern "C" char* D_00872D88;
extern "C" char D_0087C7C0[];
extern "C" char D_00880290[];
extern "C" s8 D_00872C34;
extern "C" char* D_00872CC0;
extern "C" char D_00874C40[];
extern "C" char D_008802A0[];
extern "C" char D_007C2DE0[];
extern "C" u8 D_0084F0B0[];
extern "C" u8 D_0084A2C0[];
static inline char* instA() {
    if (D_00872D88 == 0) {
        if (!D_00872D50) {
            CMessageManager_Construct(D_0087C7C0);
            func_00539F80(D_0087C7C0, CMessageManager_Destruct, D_00880290);
            D_00872D50 = 1;
        }
        D_00872D88 = D_0087C7C0;
    }
    return D_00872D88;
}
static inline char* instB() {
    if (D_00872CC0 == 0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, func_000E16E0, D_008802A0);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    return D_00872CC0;
}
struct P16 { u8 b; f32 f; int a; int c; };
struct V16 { f32 x, y, z; void* vt; };
struct S1E {
    P16 p0; P16 p1;
    u8 b20; int x24, x28, x2C, x30, x34, x38; int pad3C;
    char m40[0x40]; int x80; int x84; char pad88[0xD0 - 0x88];
    V16 vD0, vE0, vF0, v100;
    char pad110[0x164 - 0x110];
    int x164, x168, x16C, x170; u8 b174; int x178, x17C, x180, x184, x188;
    char pad18C[0x198 - 0x18C]; void* vt198; char pad19C[0x11A0 - 0x19C];
    int x11A0, x11A4, x11A8, x11AC, x11B0, x11B4;
};
extern "C" S1E* CVector_Construct11(S1E* self) {
    self->vt198 = D_0084F0B0;
    self->p0.b = 0; self->p0.f = 1.0f; self->p0.a = 0; self->p0.c = 0;
    self->p1.b = 0; self->p1.f = 1.0f; self->p1.a = 0; self->p1.c = 0;
    self->b20 = 0;
    self->x24 = 0; self->x28 = 0; self->x2C = 0; self->x30 = 0; self->x34 = 0; self->x38 = 0;
    func_001FA490(self->m40, D_007C2DE0);
    self->x80 = 0;
    self->x84 = 0;
    self->vD0.vt = D_0084A2C0; func_001F94C0(&self->vD0);
    self->vE0.vt = D_0084A2C0; func_001F94C0(&self->vE0);
    self->vF0.vt = D_0084A2C0; func_001F94C0(&self->vF0);
    self->v100.vt = D_0084A2C0; func_001F94C0(&self->v100);
    self->x164 = 3; self->x168 = 0; self->x16C = 3; self->x170 = 0; self->b174 = 1;
    self->x178 = 0; self->x17C = 0; self->x180 = 0; self->x184 = 0; self->x188 = 0;
    self->x11A0 = 0; self->x11A4 = 0; self->x11A8 = 0; self->x11AC = 0; self->x11B0 = 0; self->x11B4 = 0;
    instA();
    instB();
    func_000E1750(instB());
    func_001EC880(self);
    CSystemActor_CreateForOwner(self);
    return self;
}
/* CVector_Construct11 was func_001EC510 (address 0x001EC510); evidence: analysis/naming/names.csv */
