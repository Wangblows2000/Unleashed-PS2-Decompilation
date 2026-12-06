#include "common.h"
class UnkVirt_0025BB80 {
public:
    char pad[0x10];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
};
class CC_000FD090 {
public:
    char pad[0x2C];
    CC_000FD090();
};
class CO_000E5EE0_000E5E20 {
public:
    s32 m0;
    s32 m4;
    char pad8[0x10 - 0x8];
    char m10[0xC];
    char m1C[0xC];
    char m28[0x50 - 0x28];
    CO_000E5EE0_000E5E20();
    ~CO_000E5EE0_000E5E20();
};
class CD_CVector {
public:
    char b[0x10];
    CD_CVector(const CD_CVector&);
    ~CD_CVector();
};
extern "C" char D_007CA100[];
struct V3 { f32 x, y, z; };
extern "C" V3 D_0075DFD0;
extern "C" V3 D_0075DFE0;
extern "C" void func_0025B850();
extern "C" void* func_000E5920();
extern "C" void func_000E52E0(void*);
extern "C" void func_000FD260(CC_000FD090*, char*, s32, s32, s32);
extern "C" s32 func_000FD610(CC_000FD090*);
extern "C" void func_0025B100(void*, CC_000FD090*);
extern "C" void* func_000FC7F0(s32);
extern "C" void TObjCamera_Initialize(void*);
extern "C" void func_000DECA0(void*, f32*);
extern "C" void func_000F6A30(void*, s32, f32, CO_000E5EE0_000E5E20*, s32);
extern "C" CD_CVector func_0025BDC0(void*, f32*);
extern "C" void func_0025BE10();
extern "C" void func_0025BFF0(void*);
struct S {
    char pad0[0x8];
    UnkVirt_0025BB80* m8;
    void* mC;
    char pad10[0x18 - 0x10];
    CC_000FD090* m18;
    s32 m1C;
    s32 m20;
    char pad24[0x30 - 0x24];
    char m30[0x10];
    char m40[0x10];
    s32 m50;
};
extern "C" s32 ModeSonicMotionViewer_UpdateLoadSequence(S* self) {
    switch (self->m1C) {
    case 0:
        func_0025B850();
        func_000E52E0(func_000E5920());
        self->m8->v4();
        self->m20 = 1;
        break;
    case 1:
        self->m18 = new CC_000FD090;
        func_000FD260(self->m18, D_007CA100, 0xB, 0, 0);
        self->m20 = 2;
        break;
    case 2:
        if (func_000FD610(self->m18)) {
            func_0025B100(self->mC, self->m18);
            self->m20 = 3;
        }
        break;
    case 3:
        self->m20 = 4;
        break;
    case 4: {
        void* p = func_000FC7F0(0);
        if (p) {
            TObjCamera_Initialize(p);
            CO_000E5EE0_000E5E20 x;
            V3 a = D_0075DFD0;
            f32 b[3] = { 0.0f };
            x.m4 = 0;
            V3 c = D_0075DFE0;
            func_000DECA0(x.m10, &c.x);
            func_000DECA0(x.m1C, &a.x);
            func_000DECA0(x.m28, b);
            func_000F6A30(p, 0, 0.0f, &x, 0);
            func_0025BDC0(self->m30, b);
            func_0025BDC0(self->m40, &c.x);
            self->m50 = 0;
        }
        self->m20 = 5;
        break;
    }
    case 5:
        func_0025BE10();
        func_0025BFF0(self);
        break;
    }
    return 0;
}
/* ModeSonicMotionViewer_UpdateLoadSequence was func_0025BB80 (address 0x0025BB80); evidence: analysis/naming/names.csv */
