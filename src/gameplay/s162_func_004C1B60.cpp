#include "common.h"
extern "C" char D_00874C40[];
extern "C" char D_008984E0[];
extern "C" char* D_00872CC0;
extern "C" char D_00872C34;
extern "C" char D_00874A00[];
extern "C" char D_00898510[];
extern "C" char* D_00873264;
extern "C" char D_00872C2C;
extern "C" char D_00803558[];
extern "C" char D_008036E8[];
extern "C" char D_00803568[];
extern "C" char D_008036E0[];
extern "C" void func_000E1670(void* p);
extern "C" void func_000E16E0();
extern "C" void func_002C2510(void* p);
extern "C" void func_002C2570();
extern "C" void func_00539F80(void* p, void (*f)(), void* o);
extern "C" u32 func_000E1950(void* p, int a);
extern "C" void func_002C4FC0(void* p, int a, int b, int c, int d, int e);
extern "C" void func_002C5C30(int a, int b, int c, int d);
extern "C" void func_002194A0(void* d, void* s, const char* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, const char* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, const char* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
static inline char* inst() {
    if (D_00872CC0 == 0) {
        if (D_00872C34 == 0) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, func_000E16E0, D_008984E0);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    return D_00872CC0;
}
static inline char* inst2() {
    if (D_00873264 == 0) {
        if (D_00872C2C == 0) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, func_002C2570, D_00898510);
            D_00872C2C = 1;
        }
        D_00873264 = D_00874A00;
    }
    return D_00873264;
}
struct S1B60 { char pad[0xCC]; void* cc; u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; int d4; };
extern "C" void func_004C1690(void* p);
static inline bool busy(S1B60* s) {
    if (s->b2 || s->b1) return true;
    return false;
}
extern "C" void func_004C1B60(S1B60* self) {
    if (!busy(self)) {
        if (func_000E1950(inst(), 0) & 7) {
            char* p = inst2();
            if (p && *(u8*)p && *(void**)(p + 4)) func_002C4FC0(*(void**)(p + 4), 0x304A9, 0x64, 0, 1, 1);
        } else {
            func_002C5C30(0x304A9, 0x10, 1, 0);
        }
        if (self->d4 != 1) {
            self->d4 = 1;
            func_004C1690(self);
        } else {
            {
                CSDLIB_RCPtr_CSDLIB_CScene a(self->cc, D_00803558, D_008036E0);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
            }
            {
                CSDLIB_RCPtr_CSDLIB_CScene a(self->cc, D_00803568, D_008036E8);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
            }
            self->b1 = 1;
        }
    }
}
