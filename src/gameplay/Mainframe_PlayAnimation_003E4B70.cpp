#include "common.h"
extern "C" char D_007F4DE0[];
extern "C" char D_007F4DE8[];
extern "C" char D_007F4D80[];
extern "C" char D_007F4DA0[];
extern "C" u8 func_0046DA20(char* s);
extern "C" void func_00681230(char* buf, const char* fmt, ...);
extern "C" void func_00217920(void* a, const char* b);
extern "C" void func_002194A0(void* d, void* a, const char* b, const char* c, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* a, const char* b, const char* c) { func_002194A0(this, a, b, c, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* a, const char* b, const char* c) : Bs(a, b, c) {} virtual void v0(); char pad[0x4]; };
inline u8 chk(char* s) {
    s32 b = 0;
    if (*(s32*)(s + 0xBF0) == 3) b = func_0046DA20(s);
    return b;
}
extern "C" void Mainframe_PlayAnimation(char* s, const char* name) {
    char buf[0x28];
    if (!chk(s)) {
        func_00681230(buf, D_007F4DE0, name);
        func_00217920(s + 0x430, D_007F4D80);
        CSDLIB_RCPtr_CSDLIB_CScene x(s + 0x430, D_007F4D80, name);
        CSDLIB_RCPtrAbs_Construct2(&x, 0);
    } else {
        func_00681230(buf, D_007F4DE8, name);
        func_00217920(s + 0x430, D_007F4DA0);
        CSDLIB_RCPtr_CSDLIB_CScene y(s + 0x430, D_007F4DA0, name);
        CSDLIB_RCPtrAbs_Construct2(&y, 0);
    }
    func_00217920(s + 0x3EC, D_007F4D80);
    CSDLIB_RCPtr_CSDLIB_CScene z(s + 0x3EC, D_007F4D80, buf);
    CSDLIB_RCPtrAbs_Construct2(&z, 0);
}
/* Mainframe_PlayAnimation was func_003E4B70 (address 0x003E4B70); evidence: analysis/naming/names.csv */
