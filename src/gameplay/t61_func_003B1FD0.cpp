#include "common.h"
extern "C" char D_007EFED8[];
extern "C" void func_00217920(void* a, void* b);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003B1FD0(char* self, void** list, void* type) {
    while (*list) {
        if (type == D_007EFED8) func_00217920(self + 0x1C4, *list);
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x1C4, *list, type);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
        list++;
    }
}
