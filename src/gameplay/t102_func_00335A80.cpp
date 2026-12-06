#include "common.h"
// Registers named entries on self+0x1BC; variant chosen by D_0087F7C4 (TENTATIVE roles).
extern "C" char D_007D51B0[];
extern "C" char D_007D51C0[];
extern "C" char D_007D51D0[];
extern "C" char D_007D51E0[];
extern "C" char D_007D4FB0[];
extern "C" char D_007D51F0[];
extern "C" char D_007D5200[];
extern "C" int D_0087F7C4[];
extern "C" char D_0087F7B0[];
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00217920(void* s, void* a);
extern "C" void func_00217990(void* s, void* a, void* b);
extern "C" int func_0010D340(void* p);
extern "C" int func_0010D300(void* p);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_00335A80(char* self) {
    {
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x1BC, D_007D51B0, D_007D51C0);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    func_00217920(self + 0x1BC, D_007D51B0);
    if (D_0087F7C4[0] == 0) {
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x1BC, D_007D51D0, D_007D4FB0);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
        func_00217920(self + 0x1BC, D_007D51D0);
    } else {
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x1BC, D_007D51E0, D_007D4FB0);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
        func_00217920(self + 0x1BC, D_007D51E0);
    }
    if (func_0010D340(D_0087F7B0) || func_0010D300(D_0087F7B0)) {
        if (D_0087F7C4[0] == 0) {
            func_00217990(self + 0x1BC, D_007D51D0, D_007D51F0);
            func_00217990(self + 0x1BC, D_007D51D0, D_007D5200);
        } else {
            func_00217990(self + 0x1BC, D_007D51E0, D_007D51F0);
            func_00217990(self + 0x1BC, D_007D51E0, D_007D5200);
        }
    }
}
