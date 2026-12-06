#include "common.h"
extern "C" int D_0087F7C4[];
extern "C" char D_007FABA0[];
extern "C" char D_007FABB0[];
extern "C" char D_007FABC0[];
extern "C" char D_007FABD0[];
extern "C" char D_007FA978[];
extern "C" void LoadNcpFilesFromArchive(int a);
extern "C" int func_00222FE0(int a, void* s);
extern "C" void func_00216E00(void* o, int v);
extern "C" int func_00216E60(void* o);
extern "C" void func_00216F00(void* o);
extern "C" void func_00217140(void* o);
extern "C" void func_00217220(void* o);
extern "C" void func_00681230(void* o, void* s);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00217920(void* o, void* v);
struct Bs { Bs(void* s, void* a) { func_002194A0(this, s, a, D_007FA978, 3); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a) : Bs(s, a) {} virtual void v0(); char pad[0x4]; };
struct T { char pad0[0xC]; int c; char pad1[0x2B0]; char o2c0[1]; };
extern "C" void func_004450E0(T* t, char* a1) {
    if (*(int*)(a1 + 0x18) >= 0x20) {
        LoadNcpFilesFromArchive(t->c);
        if (D_0087F7C4[0] == 0) func_00216E00(t->o2c0, func_00222FE0(t->c, D_007FABA0));
        else func_00216E00(t->o2c0, func_00222FE0(t->c, D_007FABB0));
        if (func_00216E60(t->o2c0)) {
            func_00216F00(t->o2c0);
            func_00217140(t->o2c0);
            func_00217220(t->o2c0);
            char b[0x28];
            if (D_0087F7C4[0] == 0) func_00681230(b, D_007FABC0);
            else func_00681230(b, D_007FABD0);
            {
                CSDLIB_RCPtr_CSDLIB_CScene c(t->o2c0, b);
                CSDLIB_RCPtrAbs_Construct2(&c, 0);
            }
            func_00217920(t->o2c0, b);
        }
    }
}
