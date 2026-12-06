#include "common.h"
extern "C" {
void func_00217920(void* p, void* s);
void func_002194A0(void* d, void* s, void* a, void* b, int n);
void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
void BasicString_AssignCStr(void* p, void* s);
f32 func_00436440(int a, f32 f);
f32 func_00436490(int a, f32 f);
void func_00219030(void* p, f32 a, f32 b, void* s);
}
extern char D_007FDE98[]; extern char D_007FDE80[]; extern char D_007FDE68[];
extern f32 D_007FDDD8[]; extern f32 D_007FDDDC[];
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_004782B0(char* self) {
    func_00217920(self + 0x10, D_007FDE98);
    { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x10, D_007FDE98, D_007FDE80); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
    BasicString_AssignCStr(self + 0x64, D_007FDE80);
    f32 k0 = D_007FDDD8[0];
    f32 f0 = func_00436440(2, k0);
    f32 k1 = D_007FDDDC[0];
    f32 f1 = func_00436490(2, k1);
    func_00219030(self + 0x10, f0, f1, D_007FDE98);
    func_00217920(self + 0x10, D_007FDE80);
    { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x10, D_007FDE80, D_007FDE68); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
    BasicString_AssignCStr(self + 0x70, D_007FDE68);
    f0 = func_00436440(2, k0);
    f1 = func_00436490(2, k1);
    func_00219030(self + 0x10, f0, f1, D_007FDE80);
    *(u8*)(self + 0x90) = 1;
}
