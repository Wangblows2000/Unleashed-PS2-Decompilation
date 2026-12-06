#include "common.h"
extern "C" char D_007F0FC0[], D_007F0C78[], D_007F0C88[], D_007F0C98[], D_007F0CA8[], D_007F0FD0[];
extern "C" char D_007F0FE0[], D_007F0FE8[], D_007EFED8[];
struct P { char pad[0x1C4]; char m[1]; };
struct O { char pad[0x50]; P* p; };
extern "C" void func_003B1FD0(P* p, char** a, void* s);
extern "C" void func_00217920(void* a, void* b);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_002C5C30(int a, int b, int c, int d);
struct Bs { Bs(void* s) { func_002194A0(this, s, D_007F0FE8, D_007EFED8, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s) : Bs(s) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003B1B50(O* o) {
    char* arr[7] = { D_007F0FC0, D_007F0C78, D_007F0C88, D_007F0C98, D_007F0CA8, D_007F0FD0, 0 };
    func_003B1FD0(o->p, arr, D_007F0FE0);
    func_00217920(o->p->m, D_007F0FE8);
    CSDLIB_RCPtr_CSDLIB_CScene a(o->p->m);
    CSDLIB_RCPtrAbs_Construct2(&a, 0);
    func_002C5C30(0x1C04A9, 0x10, 1, 0);
}
