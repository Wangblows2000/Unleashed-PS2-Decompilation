#include "common.h"
extern "C" char D_007F0FC0[], D_007F0FF0[], D_007F0C78[], D_007F0C88[], D_007F0C98[], D_007F0CA8[];
extern "C" char D_007F0FF8[], D_007EFED8[], D_007F0FD0[], D_007F1000[];
extern "C" void* D_00872F48;
struct P { char pad[0x1C4]; char m[1]; };
struct O { char pad[0x50]; P* p; };
extern "C" void func_003B1FD0(P* p, char** a, void* s);
extern "C" void func_00217920(void* a, void* b);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void* func_001ED970(void* g);
extern "C" void func_003B1D70(void* v, int n);
struct Bs { Bs(void* s, char* a, char* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, char* a, char* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003B1C20(O* o) {
    char* arr[7] = { D_007F0FC0, D_007F0FF0, D_007F0C78, D_007F0C88, D_007F0C98, D_007F0CA8, 0 };
    func_003B1FD0(o->p, arr, D_007F0FF8);
    func_00217920(o->p->m, D_007F0FF8);
    {
        CSDLIB_RCPtr_CSDLIB_CScene a(o->p->m, D_007F0FF8, D_007EFED8);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    func_003B1D70(func_001ED970(D_00872F48), 1);
    CSDLIB_RCPtr_CSDLIB_CScene b(o->p->m, D_007F0FD0, D_007F1000);
    CSDLIB_RCPtrAbs_Construct2(&b, 0);
}
