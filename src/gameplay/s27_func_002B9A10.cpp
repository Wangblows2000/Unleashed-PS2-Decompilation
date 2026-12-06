#include "common.h"
extern "C" void func_002194A0(void* d, void* s, char* n, int a, int b);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, char* n, int a, int b) { func_002194A0(this, s, n, a, b); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, char* n, int a, int b) : Bs(s, n, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_002B9A10(char* self, int a, int b) {
    char* o = *(char**)(self + 0x4C);
    char* p = *(char**)(o + 0x10);
    if (p) {
        char* s = o + 0x14;
        char* str = (*(u32*)(o + 0x14) & 1) ? *(char**)(s + 8) : s + 1;
        CSDLIB_RCPtr_CSDLIB_CScene x(p, str, a, b);
        CSDLIB_RCPtrAbs_Construct2(&x, 0);
    }
}
