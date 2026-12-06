#include "common.h"
struct Mgr { u32 d[4]; };
struct W { u32 d[4]; };
extern Mgr D_00874C40;
extern W D_00898920;
extern Mgr* D_00872CC0;
extern s8 D_00872C34;
extern "C" const s32 D_00814484[];
extern "C" const s32 D_0081448C[];
extern "C" char D_00814460[], D_00814470[];
class C { public: void func_004ECBA0(); void func_004EF710(); };
typedef void (C::*PM)();
struct St { PM a; PM b; void set(PM x, PM y) { a = x; b = y; } };
extern "C" void func_000E1670(Mgr* m);
extern "C" void func_000E16E0();
extern "C" void func_00539F80(Mgr* m, void (*d)(), W* b);
extern "C" char* func_000E19A0(Mgr* m);
extern "C" int func_004E9A60(char* s);
extern "C" void func_002C5C30(int id, int a, int b, int c);
extern "C" s32 func_0053A0B0(void* p);
extern "C" int func_00217440(void* a, void* b, char* c);
extern "C" int func_00217530(void* a, void* b, char* c);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
static inline Mgr* inst() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(&D_00874C40);
            func_00539F80(&D_00874C40, func_000E16E0, &D_00898920);
            D_00872C34 = 1;
        }
        D_00872CC0 = &D_00874C40;
    }
    return D_00872CC0;
}
struct Bs { Bs(void* s, void* str) { func_002194A0(this, s, str, D_00814470, 3); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* str) : Bs(s, str) {} virtual void v0(); char pad[0x4]; };
struct E { void* n0; char p4[0x24]; void* n28; void* n2C; };
static inline void sel(E* e, void* k) {
    if (func_00217440(e->n2C, k, D_00814460) && func_00217530(e->n2C, k, D_00814460)) {
        CSDLIB_RCPtr_CSDLIB_CScene o(e->n2C, k);
        CSDLIB_RCPtrAbs_Construct2(&o, 0);
    }
}
extern "C" void func_004EF440(char* self) {
    char* m = func_000E19A0(inst());
    int idx = func_004E9A60(self);
    u32 fl = *(u32*)(m + 8);
    if (fl & 1) {
        if (idx >= 0) {
            func_002C5C30(D_00814484[0], 0, 0, 0);
            ((St*)(self + 0x7B8))->set(&C::func_004ECBA0, &C::func_004EF710);
            if (func_0053A0B0(self + 0x7B8)) (((C*)self)->*((St*)(self + 0x7B8))->a)();
        }
    } else if (fl & 2) {
        idx = -1;
        *(s32*)(self + 0x494) = idx;
        func_002C5C30(D_0081448C[0], 0, 0, 0);
        ((St*)(self + 0x7B8))->set(&C::func_004ECBA0, &C::func_004EF710);
        if (func_0053A0B0(self + 0x7B8)) (((C*)self)->*((St*)(self + 0x7B8))->a)();
    }
    if (idx >= 0) {
        E* e = (E*)(self + idx * 0x30 + 0x3E0);
        if (func_00217440(e->n2C, e->n0, D_00814460) && func_00217530(e->n2C, e->n0, D_00814460)) {
            CSDLIB_RCPtr_CSDLIB_CScene o(e->n2C, e->n0);
            CSDLIB_RCPtrAbs_Construct2(&o, 0);
        }
        if (func_00217440(e->n2C, e->n28, D_00814460) && func_00217530(e->n2C, e->n28, D_00814460)) {
            CSDLIB_RCPtr_CSDLIB_CScene o(e->n2C, e->n28);
            CSDLIB_RCPtrAbs_Construct2(&o, 0);
        }
    }
}
