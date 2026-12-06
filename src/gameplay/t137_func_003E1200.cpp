#include "common.h"
extern "C" char D_007F4BC0[];
extern "C" char D_007F4B80[];
extern "C" char D_007F4918[];
extern "C" char D_007F4B90[];
extern "C" char D_007F4BA0[];
extern "C" char D_007F4BB0[];
extern "C" char D_007F4A68[];
extern "C" char D_007F4A78[];
extern "C" char D_007F48F0[];
extern "C" char D_007F48A0[];
extern "C" char D_007F48B0[];
extern "C" char D_007F48C0[];
extern "C" u8 D_00873580;
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" int func_00217440(void* s, void* a, int n);
extern "C" int func_00681230(char* buf, void* f, void* a, int n);
struct Bs { Bs(void* s, void* a) { func_002194A0(this, s, a, D_007F4BC0, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a) : Bs(s, a) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003E1200(char* self) {
    { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x4FC, D_007F4B80); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
    { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x4FC, D_007F4918); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
    { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x4FC, D_007F4B90); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
    if (func_00217440(self + 0x4FC, D_007F4BA0, 0) == 0) { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x4FC, D_007F4BA0); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
    if (func_00217440(self + 0x4FC, D_007F4BB0, 0) == 0) { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x4FC, D_007F4BB0); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
    { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x4FC, D_007F4A68); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
    { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x4FC, D_007F4A78); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
    {
        u32 n = 4;
        if (D_00873580 && *(u32*)(self + 0x92C) < 4) n = *(u32*)(self + 0x92C);
        for (u32 i = 0; i < n; i++) {
            char buf[0x20];
            func_00681230(buf, D_007F48F0, D_007F48A0, i + 1);
            CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x4FC, buf); CSDLIB_RCPtrAbs_Construct2(&a, 0);
        }
    }
    {
        u32 n = 4;
        if (D_00873580 && *(u32*)(self + 0x92C) < 4) n = *(u32*)(self + 0x92C);
        for (u32 i = 0; i < n; i++) {
            char buf[0x20];
            func_00681230(buf, D_007F48F0, D_007F48B0, i + 1);
            CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x4FC, buf); CSDLIB_RCPtrAbs_Construct2(&a, 0);
        }
    }
    {
        u32 n = 4;
        if (D_00873580 && *(u32*)(self + 0x92C) < 4) n = *(u32*)(self + 0x92C);
        for (u32 i = 0; i < n; i++) {
            char buf[0x20];
            func_00681230(buf, D_007F48F0, D_007F48C0, i + 1);
            CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x4FC, buf); CSDLIB_RCPtrAbs_Construct2(&a, 0);
        }
    }
}
