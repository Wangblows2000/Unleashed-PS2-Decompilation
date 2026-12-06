#include "common.h"
extern "C" {
void func_00218440(void* p, f32 f);
s32 func_00100740(void* p, void* s);
void func_000DCC90(void* t, void* s);
void func_000D2760(void* t, int f);
u8 func_0047A1E0(void* self, void* t);
void func_0047A0C0(void* self);
void func_002194A0(void* d, void* s, void* a, void* b, int n);
void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
void BasicString_AssignCStr(void* p, void* s);
}
extern char D_007FDE68[]; extern char D_007FDE70[]; extern char D_007FDE78[]; extern char D_007FE020[];
struct S16 { u32 w0; char c[4]; u32 p; };
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 3); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_00479EE0(char* self) {
    func_00218440(self + 0x1D0, *(f32*)(self + 0x190));
    if (func_00100740(self + 0x1E8, D_007FDE68) == 0) {
        S16 t;
        func_000DCC90(&t, D_007FDE68);
        u8 r = func_0047A1E0(self, &t);
        func_000D2760(&t, -1);
        if (r) {
            { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x1D0, D_007FE020, D_007FDE70); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
            BasicString_AssignCStr(self + 0x1E8, D_007FDE70);
        }
    }
    if (func_00100740(self + 0x1E8, D_007FDE78) == 0) {
        S16 t2;
        func_000DCC90(&t2, D_007FDE78);
        u8 r2 = func_0047A1E0(self, &t2);
        func_000D2760(&t2, -1);
        if (r2) func_0047A0C0(self);
    }
}
