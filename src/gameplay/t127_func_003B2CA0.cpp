#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
struct Mg { char p0[8]; void* m8; };
struct Pd { char p0[8]; u32 m8; };
struct CC_00681230 { char pad[0x28]; CC_00681230(const char* s); };
extern "C" {
void func_002194A0(void* d, void* s, void* a, void* b, int n);
void func_002C2510(void*);
void func_002C2570(void*, s32);
extern Mg* D_00873264;
extern s8 D_00872C2C;
extern Mg D_00874A00;
extern u8 D_00890F70[];
void func_000E1670(void*);
void func_000E16E0(void*, s32);
extern void* D_00872CC0;
extern s8 D_00872C34;
extern u8 D_00874C40[];
extern u8 D_00890F80[];
Pd* func_000E19A0(void*);
void func_003AD600(void*);
void func_003B28F0(void*);
void func_003B2700(void*);
void func_003B2B50(void*);
void func_003ADA30(void*);
s32 func_00216890(void*, f32);
extern void* D_0087307C;
extern s32 D_00871C90;
extern u8 D_00873474;
extern char D_007EFF08[];
extern char D_007EFF18[];
s32 func_00217440(void*, void*, void*);
void func_00217920(void*, void*);
void func_002C1FC0(void*, s32, s32);
s32 func_002C5C30(s32, s32, s32, s32);
}
static inline Mg* Mgr() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(&D_00874A00);
            __register_global_object(&D_00874A00, (void*)func_002C2570, D_00890F70);
            D_00872C2C = 1;
        }
        D_00873264 = &D_00874A00;
    }
    return D_00873264;
}
static inline void* Mgr1() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            __register_global_object(D_00874C40, (void*)func_000E16E0, D_00890F80);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    return D_00872CC0;
}
struct B2 { B2(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public B2 { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : B2(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void CSDLIB_RCPtrAbs_Construct2(const CSDLIB_RCPtr_CSDLIB_CScene&, s32);
struct S {
    char p0[0x5E4]; char m5E4[0xA2C - 0x5E4]; s32 mA2C; char pA30[4];
    u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1;
    bool busy() { if (b2 || b3) return true; return false; }
    bool on() { return *((u8*)this + 0xA34) & 1; }
};
extern "C" void func_003B2CA0(S* s) {
    s32 b = (*((u8*)s + 0xA34) & 1) != 0;
    if (!b) {
        func_003AD600(s);
        func_003B28F0(s);
        return;
    }
    if ((u8)func_00216890(D_0087307C, 33.5f)) {
        CC_00681230 n(D_007EFF08);
        if (func_00217440(s->m5E4, &n, 0)) {
            CSDLIB_RCPtrAbs_Construct2(CSDLIB_RCPtr_CSDLIB_CScene(s->m5E4, &n, D_007EFF18), 0);
            func_00217920(s->m5E4, &n);
            if (Mgr()->m8) func_002C1FC0(Mgr()->m8, D_00871C90, 0);
        }
    }
    if (!(u8)func_00216890(D_0087307C, 33.5f)) {
        func_003B2700(s);
        if (!s->busy()) {
            s32 k = s->mA2C;
            if (func_000E19A0(Mgr1())->m8 & 0x30) {
                k = (k + 1) % 2;
                if (D_00873474 && k >= 0) k = 0;
            }
            if (k != s->mA2C) {
                s->mA2C = k;
                func_003B2B50(s);
                func_002C5C30(0x904A9, 0x10, 1, 0);
            }
            func_003ADA30(s);
            func_003B28F0(s);
        }
    }
}
