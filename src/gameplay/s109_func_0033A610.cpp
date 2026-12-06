#include "common.h"
extern "C" char D_007D5320[], D_007D5308[], D_007D4FB8[], D_007D5080[], D_007D4FB0[];
extern "C" char D_007D5050[], D_007D50A0[], D_007D5090[], D_007D50B0[], D_007D50C0[], D_007D50E0[], D_007D50D0[], D_007D50F0[];
struct Tbl { char* a[9]; };
extern "C" void func_00218350(void*, void*, void*);
extern "C" void func_00217340(void*, void*);
extern "C" void func_002178B0(void*, void*);
extern "C" void func_00217600(void*, void*, f32);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_0033A610(char* self) {
    func_00218350(self + 0x18C, D_007D5320, D_007D5308);
    func_00217340(self + 0x18C, D_007D5320);
    func_002178B0(self + 0x18C, D_007D5320);
    char* t[9] = { D_007D5050, D_007D50A0, D_007D5090, D_007D50B0, D_007D50C0, D_007D50E0, D_007D50D0, D_007D50F0, 0 };
    u32 i = 0;
    goto test;
body:
    {
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x1A4, t[i], D_007D4FB8);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    i++;
test:
    if (t[i]) goto body;
    {
        CSDLIB_RCPtr_CSDLIB_CScene b(self + 0x1A4, D_007D5080, D_007D4FB0);
        CSDLIB_RCPtrAbs_Construct2(&b, 0);
    }
    func_00217600(self + 0x1A4, D_007D5080, 0.0f);
    func_00217340(self + 0x1A4, D_007D5080);
    *(f32*)(self + 0x134) = *(f32*)(self + 0x130);
    *(f32*)(self + 0x144) = *(f32*)(self + 0x148);
    *(f32*)(self + 0x138) = *(f32*)(self + 0x13C);
}
