// near miss: 22/63, s0/s1 swapped (this vs this+0x6B0), float reg order; 3.0.3 fixes regs but beqz
#include "common.h"
extern "C" {
int func_002173B0(void* a, void* b);
void func_002194A0(void* d, void* s, void* a, void* b, int n);
void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
void func_004E7B50(void* s, int f);
}
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 3); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" char D_00814410[], D_00814420[], D_00814458[];
struct V3 { f32 x, y, z; void Set(f32 a, f32 b, f32 c) { x = a; y = b; z = c; } };
extern V3 D_008A4618;
struct S {
    char pad[0x6B0]; char scene[0x7B8 - 0x6B0]; V3 prev; V3 cur;
    void Run() {
        char* sc = scene;
        if (func_002173B0(sc, D_00814420)) {
            CSDLIB_RCPtr_CSDLIB_CScene a(sc, D_00814410, D_00814458); CSDLIB_RCPtrAbs_Construct2(&a, 0);
            CSDLIB_RCPtr_CSDLIB_CScene b(sc, D_00814420, D_00814458); CSDLIB_RCPtrAbs_Construct2(&b, 0);
            prev.Set(cur.x, cur.y, cur.z);
            cur.Set(D_008A4618.x, D_008A4618.y, D_008A4618.z);
        }
        func_004E7B50(this, 0);
    }
};
extern "C" void func_004EC280(S* s) {
    s->Run();
}
