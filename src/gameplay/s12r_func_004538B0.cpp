#include "common.h"
struct T1 { char b[0x40]; };
struct T2 { u8 b0; char p1[3]; void* x4; char p8[0x38]; };
struct R1 { char p0[8]; u32 x8; };
extern "C" T1* D_00872CC0;
extern "C" s8 D_00872C34;
extern "C" T1 D_00874C40;
extern "C" T2* D_00873264;
extern "C" s8 D_00872C2C;
extern "C" T2 D_00874A00;
extern "C" char D_00897C70[];
extern "C" char D_00897CA0[];
extern "C" void func_000E1670(T1*);
extern "C" void func_000E16E0();
extern "C" void func_002C2510(T2*);
extern "C" void func_002C2570();
extern "C" void func_00539F80(void*, void*, void*);
static inline T1* I1() {
    if (D_00872CC0 == 0) {
        if (!D_00872C34) {
            func_000E1670(&D_00874C40);
            func_00539F80(&D_00874C40, (void*)func_000E16E0, D_00897C70);
            D_00872C34 = 1;
        }
        D_00872CC0 = &D_00874C40;
    }
    return D_00872CC0;
}
static inline T2* I2() {
    if (D_00873264 == 0) {
        if (!D_00872C2C) {
            func_002C2510(&D_00874A00);
            func_00539F80(&D_00874A00, (void*)func_002C2570, D_00897CA0);
            D_00872C2C = 1;
        }
        D_00873264 = &D_00874A00;
    }
    return D_00873264;
}
extern "C" char D_007FB948[];
extern "C" char D_007FB998[];
extern "C" char D_007FB8B0[];
extern "C" char D_007FB8B8[];
extern "C" char D_007FB9C0[];
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* b) { func_002194A0(this, s, D_007FB948, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* b) : Bs(s, b) {} virtual void v0(); char pad[0x4];
    void run(int f) { CSDLIB_RCPtrAbs_Construct2(this, f); } };
class CO_00219E90_003171F0 { public: char b[8]; CO_00219E90_003171F0(void* s, void* a, void* b); ~CO_00219E90_003171F0(); };
struct Obj { char p0[0x124]; char x124[0x40]; void* x164; void* x168; char p16C[0x10]; s32 x17C; s32 x180; };
extern "C" R1* func_000E19A0(T1*);
extern "C" void func_00455E00(Obj*);
extern "C" u32 func_000E1950(T1*, s32);
extern "C" void func_002C4FC0(void*, s32, s32, s32, s32, s32);
extern "C" void func_002C5C30(s32, s32, s32, s32);
extern "C" s32 func_00217530(void*, void*, void*);
extern "C" s32 func_00451ED0(Obj*);
extern "C" u8 D_008721D8;
extern "C" f32 D_008721D0;
extern "C" f32 D_008721D4;
extern "C" f32 func_00317410(CO_00219E90_003171F0*);
extern "C" f32 func_00317400(CO_00219E90_003171F0*);
extern "C" void func_00348710(void*, f32, f32, s32, s32, s32);
extern "C" void* func_0047D8A0();
extern "C" s32 func_0047DAA0(void*);
extern "C" f32 D_008721B8;
extern "C" f32 D_008721BC;
extern "C" f32 D_008721C0;
extern "C" f32 D_008721C4;
extern "C" void func_00348E40(void*, f32, s32, s32);
extern "C" void func_00348BB0(void*, f32, s32, s32);
extern "C" void func_00343AC0(void*, f32);
extern "C" void func_003432D0(void*);
extern "C" void func_004538B0(Obj* o) {
    R1* r = func_000E19A0(I1());
    if (r->x8 & 1) {
        func_00455E00(o);
        if (func_000E1950(I1(), 0) & 7) {
            T2* p = I2();
            if (p && p->b0 && p->x4) func_002C4FC0(p->x4, 0x104A9, 100, 0, 1, 1);
        } else {
            func_002C5C30(0x104A9, 0x10, 1, 0);
        }
    } else if (r->x8 & 2) {
        if (func_000E1950(I1(), 0) & 7) {
            T2* p = I2();
            if (p && p->b0 && p->x4) func_002C4FC0(p->x4, 0x304A9, 100, 0, 1, 1);
        } else {
            func_002C5C30(0x304A9, 0x10, 1, 0);
        }
    }
    if (func_00217530(o->x124, D_007FB948, D_007FB8B0)) {
        CSDLIB_RCPtr_CSDLIB_CScene(o->x124, D_007FB998).run(0);
        CO_00219E90_003171F0 c(o->x124, D_007FB948, D_007FB9C0);
        s32 s2v = o->x17C;
        s32 k = func_00451ED0(o);
        switch (k) {
        case 4: k = 5; break;
        case 5: k = 4; break;
        }
        if (D_008721D8) {
            func_00348710(o->x168, D_008721D0 + D_008721D4, func_00317410(&c), k, s2v, 1);
        } else {
            f32 t = D_008721D0 + func_00317400(&c);
            func_00348710(o->x168, t, func_00317410(&c), k, s2v, 1);
        }
        if (!(s8)func_0047DAA0(func_0047D8A0())) {
            func_00348E40(o->x168, D_008721B8, k, s2v);
            func_00348BB0(o->x168, D_008721BC, k, s2v);
        } else {
            func_00348E40(o->x168, D_008721C0, k, s2v);
            func_00348BB0(o->x168, D_008721C4, k, s2v);
        }
    }
    if (r->x8 & 3) {
        o->x180 = 1;
        CSDLIB_RCPtr_CSDLIB_CScene(o->x124, D_007FB8B8).run(0);
        func_00343AC0(o->x164, 1.0f);
        func_003432D0(o->x168);
    }
}
