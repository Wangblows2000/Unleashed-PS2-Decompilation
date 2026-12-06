#include "common.h"
extern "C" void* D_00872CC0;
extern "C" s8 D_00872C34;
extern "C" char D_00874C40[];
extern "C" char D_00897C70[];
struct S12aSndB { u8 m0; char pad[3]; void* m4; };
extern "C" S12aSndB* D_00873264;
extern "C" s8 D_00872C2C;
extern "C" char D_00874A00[];
extern "C" char D_00897CA0[];
extern "C" char D_007FB8F0[];
extern "C" char D_007FB900[];
extern "C" char D_007FB9A0[];
extern "C" char D_007FB988[];
extern "C" char D_007FB8B0[];
extern "C" void func_000E1670(void*);
extern "C" void func_000E16E0(void*);
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570(void*);
extern "C" void func_00539F80(void*, void*, void*);
struct S12aFl { char pad[8]; u32 m8; };
extern "C" S12aFl* func_000E19A0(void*);
extern "C" u32 func_000E1950(void*, s32);
extern "C" void func_00451C30(void*);
extern "C" void func_00681230(char*, const char*, ...);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00453280(void*);
extern "C" void func_00217920(void*, void*);
extern "C" void func_002C4FC0(void*, s32, s32, s32, s32, s32);
extern "C" void func_002C5C30(s32, s32, s32, s32);
extern "C" void func_003432D0(void*);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
struct S12aObj {
    char pad[0x124];
    char m124[0x164 - 0x124];
    void* m164;
    char pad168[4];
    u8 b0 : 1;
    u8 b1 : 1;
    char pad16d[0x174 - 0x16D];
    s32 m174;
    char pad178[4];
    s32 m17C;
    void setB1(bool v) { b1 = v; }
};
static inline void* s12a_getA() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, (void*)func_000E16E0, D_00897C70);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    return D_00872CC0;
}
static inline S12aSndB* s12a_getB() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_00897CA0);
            D_00872C2C = 1;
        }
        D_00873264 = (S12aSndB*)D_00874A00;
    }
    return D_00873264;
}
static inline void s12a_snd(s32 id) {
    if (func_000E1950(s12a_getA(), 0) & 7) {
        S12aSndB* b = s12a_getB();
        if (b && b->m0 && b->m4) func_002C4FC0(b->m4, id, 0x64, 0, 1, 1);
    } else {
        func_002C5C30(id, 0x10, 1, 0);
    }
}
extern "C" void func_00452C90(S12aObj* s) {
    u32 fl = func_000E19A0(s12a_getA())->m8;
    if (fl & 2) {
        func_00451C30(s);
    } else if (fl & 1) {
        s32 n = s->m174;
        if (n >= 0) {
            char buf[0x20];
            func_00681230(buf, D_007FB8F0, n + 1);
            if (n == 3) func_00681230(buf, D_007FB900, buf);
            {
                CSDLIB_RCPtr_CSDLIB_CScene a(s->m124, buf, D_007FB9A0);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
            }
            s->m17C = 0;
            s->setB1(false);
            func_00453280(s);
            func_00217920(s->m124, D_007FB988);
            {
                CSDLIB_RCPtr_CSDLIB_CScene a(s->m124, D_007FB988, D_007FB8B0);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
            }
            s12a_snd(0x104A9);
            func_003432D0(s->m164);
            s12a_snd(0x104A9);
        }
    }
}
