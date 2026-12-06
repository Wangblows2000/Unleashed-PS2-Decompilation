#include "common.h"
extern "C" char D_007FB948[];
extern "C" char D_007FB8B0[];
extern "C" char D_007FBA18[];
extern "C" void func_00343AC0(int a, f32 f);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00217920(void* d, void* s);
extern "C" void func_00218A70(void* d, void* a, void* b, int c);
struct Bs { Bs(void* s) { func_002194A0(this, s, D_007FB948, D_007FB8B0, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s) : Bs(s) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_00455D50(char* self) {
    int v = *(int*)(self + 0x17C);
    if (v < 0) return;
    *(int*)(self + 0x180) = 2;
    func_00343AC0(*(int*)(self + 0x164), 0.0f);
    CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x124);
    CSDLIB_RCPtrAbs_Construct2(&a, 0);
    func_00217920(self + 0x124, D_007FB948);
    func_00218A70(self + 0x124, D_007FB948, D_007FBA18, v);
}
