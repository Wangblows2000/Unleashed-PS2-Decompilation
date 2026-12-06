#include "common.h"
extern "C" char D_007FBC48[];
extern "C" char D_007FBC50[];
extern "C" char D_007FBBE0[];
struct S5 { u32 w0; int w[4]; };
extern "C" S5 D_00765780[];
extern "C" void func_00217920(void* a, char* s);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_0045C3E0(void* a);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
struct Q { char pad[0xF0]; char* f0; };
struct Obj { char pad0[0x18]; f32 f18; char pad1[0x7C - 0x1C]; int cnt; char pad2[0x108 - 0x80]; Q* p; };
extern "C" void func_0045CED0(Obj* self) {
    f32 m = 0.0f;
    for (u32 i = 0; i < 18; i++) {
        S5 t = D_00765780[i];
        if ((f32)t.w0 > m) m = (f32)t.w0;
    }
    if (self->f18 < m) func_00217920(self->p->f0, D_007FBC48);
    func_00217920(self->p->f0, D_007FBC50);
    CSDLIB_RCPtr_CSDLIB_CScene a(self->p->f0, D_007FBC48, D_007FBBE0);
    CSDLIB_RCPtrAbs_Construct2(&a, 0);
    CSDLIB_RCPtr_CSDLIB_CScene b(self->p->f0, D_007FBC50, D_007FBBE0);
    CSDLIB_RCPtrAbs_Construct2(&b, 0);
    func_0045C3E0(self);
    self->cnt++;
}
