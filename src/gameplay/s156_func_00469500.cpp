#include "common.h"
extern "C" char D_007FCC48[];
extern "C" char D_007FCC58[];
extern "C" char D_007FCCD8[];
extern "C" char D_007FCCE8[];
extern "C" char D_007FCBA8[];
extern "C" char D_007FCCE8[];
extern "C" u8 D_00872340;
extern "C" int func_00364F90();
extern "C" int func_00367270(int a, int b);
extern "C" void func_00681230(void* d, char* s);
extern "C" int func_002173B0(void* a, void* b);
extern "C" int func_00217440(void* a, void* b, void* c);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" int func_0046DA20(void* s);
extern "C" void func_0046C200(void* s);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
static inline char* O(void* s) { return (char*)s + 0x24C; }
struct Nm { char b[0x20]; };
struct Obj { char pad0[0x2C]; unsigned f0:4; unsigned f:1; char pad1[0x4C - 0x2D]; int st; char pad2[0x24C-0x50]; char sub[8]; };
extern "C" void func_00469500(Obj* self) {
    if (func_00367270(func_00364F90(), 10)) {
        Nm name;
        if (!(u8)func_0046DA20(self)) func_00681230(&name, D_007FCC48);
        else func_00681230(&name, D_007FCC58);
        if (func_002173B0(self->sub, &name)) {
            char* list[3] = { D_007FCCD8, D_007FCCE8, 0 };
            for (int i = 0; list[i]; i++) {
                if (func_00217440(self->sub, &name, list[i])) {
                    CSDLIB_RCPtr_CSDLIB_CScene a(self->sub, &name, list[0]);
                    CSDLIB_RCPtrAbs_Construct2(&a, 0);
                }
            }
            if (self->st == 7) {
                if (func_00217440(self->sub, &name, D_007FCBA8)) {
                    CSDLIB_RCPtr_CSDLIB_CScene b(self->sub, &name, D_007FCCE8);
                    CSDLIB_RCPtrAbs_Construct2(&b, 0);
                }
            }
        }
        if (self->f && func_002173B0(self->sub, &name)) { func_0046C200(self);
if (D_00872340) *(int*)((char*)self + 0xBF0) = 4; }
    }
}
