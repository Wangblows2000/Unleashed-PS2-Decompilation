#include "common.h"
extern "C" char D_007EFEB0[], D_007EFEC0[], D_007EFED0[], D_007EFED8[], D_007EFEE0[], D_007EFEE8[];
extern "C" void* D_00872F48;
extern "C" int func_001ED7D0(void* a, int b, int c);
extern "C" int func_00217440(void* m, char* a, char* b);
extern "C" int func_002173B0(void* m, char* a);
extern "C" void func_002178B0(void* m, char* a);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, char* a, char* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, char* a, char* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
struct S878 { char pad[0x878]; void* m; };
extern "C" void func_0039EB20(S878* s) {
    if (func_001ED7D0(D_00872F48, 0, 0) == 0) {
        if (func_00217440(s->m, D_007EFEB0, D_007EFED0)) {
            if (func_002173B0(s->m, D_007EFEB0)) {
                func_002178B0(s->m, D_007EFEB0);
            }
        }
        if (func_002173B0(s->m, D_007EFEB0)) {
            if (func_00217440(s->m, D_007EFEB0, D_007EFED8) || func_00217440(s->m, D_007EFEB0, D_007EFEE0)) {
                CSDLIB_RCPtr_CSDLIB_CScene x(s->m, D_007EFEB0, D_007EFEE0);
                CSDLIB_RCPtrAbs_Construct2(&x, 0);
            }
        }
    } else {
        if (func_00217440(s->m, D_007EFEC0, D_007EFED0)) {
            if (func_002173B0(s->m, D_007EFEC0)) {
                func_002178B0(s->m, D_007EFEC0);
            }
        }
        if (func_002173B0(s->m, D_007EFEC0)) {
            if (func_00217440(s->m, D_007EFEC0, D_007EFED8) || func_00217440(s->m, D_007EFEC0, D_007EFEE8)) {
                CSDLIB_RCPtr_CSDLIB_CScene x(s->m, D_007EFEC0, D_007EFEE8);
                CSDLIB_RCPtrAbs_Construct2(&x, 0);
            }
        }
    }
}
