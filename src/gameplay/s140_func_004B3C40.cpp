#include "common.h"
extern "C" char D_00802EA0[];
extern "C" char D_00802DA0[];
extern "C" char D_00802D70[];
extern "C" int func_004B8000(void*);
extern "C" int func_00217440(void*, void*, void*);
extern "C" int func_00217530(void*, void*, void*);
extern "C" int func_00217A50(void*, void*);
extern "C" void func_002178B0(void*, void*);
extern "C" void func_00217920(void*, void*);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_004B3C40(char* s) {
    if (func_004B8000(s)) {
        if (!func_00217440(s + 0x240, D_00802EA0, D_00802DA0)) {
            CSDLIB_RCPtr_CSDLIB_CScene a(s + 0x240, D_00802EA0, D_00802DA0);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
        }
        if (func_00217530(s + 0x240, D_00802EA0, D_00802DA0)) {
            if (!func_00217A50(s + 0x240, D_00802EA0)) {
                func_002178B0(s + 0x240, D_00802EA0);
                *(u8*)(s + 0x614) = 0;
            }
        }
    } else {
        if (func_00217A50(s + 0x240, D_00802EA0) || func_00217440(s + 0x240, D_00802EA0, D_00802DA0)) {
            func_00217920(s + 0x240, D_00802EA0);
            CSDLIB_RCPtr_CSDLIB_CScene b(s + 0x240, D_00802EA0, D_00802D70);
            CSDLIB_RCPtrAbs_Construct2(&b, 0);
        }
    }
}
