#include "common.h"
extern "C" char D_007FDE58[];
extern "C" char D_007FDE88[];
extern "C" char D_007FDE68[];
extern "C" char D_007FDEA0[];
struct P2 { f32 a, b; };
extern "C" P2 D_007FDDD0[];
extern "C" char D_007FDDD4[];
extern "C" f32 D_007FDDD8[];
extern "C" f32 D_007FDDDC[];
extern "C" char* D_00766570[];
extern "C" void func_00217920(void* a, void* b);
extern "C" void BasicString_AssignCStr(void* a, void* b);
extern "C" f32 func_00436440(int a, f32 f);
extern "C" f32 func_00436490(int a, f32 f);
extern "C" void func_00219030(void* a, void* b, f32 x, f32 y);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_00478420(char* self) {
    { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x10, D_007FDE58, D_007FDE88); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
    BasicString_AssignCStr(self + 0x28, D_007FDE88);
    {
        f32 lo = func_00436440(2, D_007FDDD0[*(int*)(self + 0x8C)].a);
        f32 hi = func_00436490(2, *(f32*)(D_007FDDD4 + (*(int*)(self + 0x8C) << 3)));
        func_00219030(self + 0x10, D_007FDE58, lo, hi);
    }
    int i = 0;
    do {
        { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x10, D_00766570[i], D_007FDE88); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
        BasicString_AssignCStr(self + 0x40 + i * 12, D_007FDE88);
        i++;
    } while (i < 3);
    func_00217920(self + 0x10, D_007FDEA0);
    { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x10, D_007FDEA0, D_007FDE68); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
    BasicString_AssignCStr(self + 0x7C, D_007FDE68);
    {
        f32 lo = func_00436440(2, D_007FDDD8[0]);
        f32 hi = func_00436490(2, D_007FDDDC[0]);
        func_00219030(self + 0x10, D_007FDEA0, lo, hi);
    }
    self[0x90] = 1;
}
