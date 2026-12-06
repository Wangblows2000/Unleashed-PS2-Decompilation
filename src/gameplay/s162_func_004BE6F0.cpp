#include "common.h"
extern "C" char D_00874C40[];
extern "C" char D_00898490[];
extern "C" char* D_00872CC0;
extern "C" char D_00872C34;
extern "C" char* D_00803288[];
extern "C" char* D_008032A0[];
extern "C" char* D_008032D0[];
extern "C" char D_00803340[];
extern "C" char D_00803348[];
extern "C" void func_000E1670(void* p);
extern "C" void func_000E16E0();
extern "C" void func_00539F80(void* p, void (*f)(), void* o);
extern "C" char* func_000E19A0(void* p);
extern "C" int func_004BEF50(void* p);
extern "C" int func_004BF0D0(void* p);
extern "C" void func_00445C80(void* p);
extern "C" int func_002173B0(void* p, void* a);
extern "C" int func_00217440(void* p, void* a, void* b);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a) { func_002194A0(this, s, a, D_00803348, 3); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a) : Bs(s, a) {} virtual void v0(); char pad[0x4]; };
static inline char* inst() {
    if (D_00872CC0 == 0) {
        if (D_00872C34 == 0) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, func_000E16E0, D_00898490);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    return D_00872CC0;
}
static inline void blk(char* s, char* p) {
    if (func_002173B0(s + 0x724, p) && func_00217440(s + 0x724, p, D_00803340)) {
        CSDLIB_RCPtr_CSDLIB_CScene a(s + 0x724, p);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
}
extern "C" void func_004BE6F0(char* s) {
    if (*(u8*)(s + 0x180) == 0) return;
    if (func_004BEF50(s)) return;
    if (func_004BF0D0(s)) return;
    char* in = func_000E19A0(inst());
    if (*(u8*)(s + 0x182) == 1 && (*(u32*)(in + 8) & 1)) {
        func_00445C80(s);
        *(int*)(s + 0x170) = 0;
    }
    blk(s, D_00803288[0]);
    blk(s, D_008032A0[0]);
    blk(s, D_008032D0[0]);
}
