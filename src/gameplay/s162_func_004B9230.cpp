#include "common.h"
extern "C" char D_00874C40[];
extern "C" char D_00898440[];
extern "C" char* D_00872CC0;
extern "C" char D_00872C34;
extern "C" char D_008031B0[];
extern "C" char D_00803080[];
extern "C" char D_008031C8[];
extern "C" void func_000E1670(void* p);
extern "C" void func_000E16E0();
extern "C" void func_00539F80(void* p, void (*f)(), void* o);
extern "C" char* func_000E19A0(void* p);
extern "C" void func_004B2CE0(void* p);
extern "C" void func_004BA210(void* p);
extern "C" s16 func_004BD990();
extern "C" s16 func_004BDD20();
extern "C" s16 func_004BDA40();
extern "C" s16 func_004BE280();
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" int func_00217440(void* p, void* a, void* b);
struct Bs { Bs(void* s) { func_002194A0(this, s, D_008031B0, D_00803080, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s) : Bs(s) {} virtual void v0(); char pad[0x4]; };
static inline char* inst() {
    if (D_00872CC0 == 0) {
        if (D_00872C34 == 0) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, func_000E16E0, D_00898440);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    return D_00872CC0;
}
static inline bool ok(char* s) {
    f32 z = 0.0f;
    if (*(u8*)(s + 0x618) == 0 && *(u8*)(s + 0x619) == 0 && *(f32*)(s + 0x654) == z) return true;
    return false;
}
extern "C" void func_004B9230(char* s) {
    func_004B2CE0(s);
    if ((*(u32*)(func_000E19A0(inst()) + 8) & 2) && ok(s)) {
        if (!func_00217440(s + 0x2E4, D_008031B0, D_00803080) && !func_00217440(s + 0x2E4, D_008031B0, D_008031C8)) {
            func_004BA210(s);
            s16 st = *(s16*)(s + 0x678);
            s16 r;
            if (st == 0) r = func_004BD990() / 12;
            else if (st == 1) r = (func_004BDD20() + 0x60) / 12;
            else if (st == 2) r = (func_004BDA40() + 0x90) / 12;
            else if (st == 3) r = (func_004BE280() + 0xB4) / 12;
            else r = 0;
            *(s16*)(s + 0x664) = r;
            CSDLIB_RCPtr_CSDLIB_CScene a(s + 0x2E4);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
        }
    }
}
