#include "common.h"
class UnkVirt_00473000 { public: virtual void v0(); virtual void v1(); char pad[0x40]; };
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" void func_000DA190(void* p);
extern "C" void NNTexList_Destruct(void* p, s32 a);
extern "C" void NNMotionObject_Destruct(void* p, s32 a);
extern "C" void Gimmick_Destruct(void* p, s32 a);
extern "C" void func_000D6BF0(void* p);
extern "C" u8 D_0085A330[];
extern "C" u8 D_0085A360[];
struct S473000 {
    char pad0[0x1C]; void* vp1c; char pad1[0x48 - 0x20]; void* vp48;
    char pad2[0x170 - 0x4C]; s32 w170; char pad3[0x180 - 0x174]; UnkVirt_00473000 m180;
    char pad4[0x2C0 - 0x180 - sizeof(UnkVirt_00473000)]; char m2c0[0x20]; C_0084A2C0 m2e0; char pad5[0x10]; C_0084A2C0 m300;
};
extern "C" S473000* CTransformGimmick_Destruct(S473000* self, s16 flags) {
    if (self) {
        self->vp1c = D_0085A330;
        self->vp48 = D_0085A360;
        self->m180.v1();
        func_000DA190(self->m2c0);
        self->w170 = 0;
        self->m300.C_0084A2C0::~C_0084A2C0();
        self->m2e0.C_0084A2C0::~C_0084A2C0();
        NNTexList_Destruct(self->m2c0, -1);
        NNMotionObject_Destruct(&self->m180, -1);
        Gimmick_Destruct(self, 0);
        if (flags > 0) func_000D6BF0(self);
    }
    return self;
}
/* CTransformGimmick_Destruct was func_00473000 (address 0x00473000); evidence: analysis/naming/names.csv */
