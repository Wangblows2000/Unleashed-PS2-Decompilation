#include "common.h"
struct Z { s8 v; };
extern "C" {
void func_002194A0(void* d, void* s, const char* a, const char* b, s32 n);
void CSDLIB_RCPtrAbs_Construct2(void* p, s32 f);
s32 func_002B99E0(void* p, void* s, const char** tab, Z z);
void func_002B9A10(void* p, const char* s, s32 n);
void func_002C5C30(void* p, s32 a, s32 b, s32 c);
extern char D_00814420[];
extern char D_00814410[];
extern char D_00814458[];
extern char D_00814460[];
extern char D_00814468[];
extern void* D_00814498[];
}
struct Bs { Bs(void* s, const char* a, const char* b, s32 n) { func_002194A0(this, s, a, b, n); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, const char* a, const char* b, s32 n) : Bs(s, a, b, n) {} virtual void v0(); char pad[0x4]; };
extern "C" s32 func_004E98E0(char* self) {
    const char* tab[3] = { D_00814420, D_00814410, 0 };
    s32 old = *(s32*)(self + 0x490);
    s32 n = func_002B99E0(*(void**)(self + 0x52C), self + 0x6B0, tab, Z());
    *(s32*)(self + 0x490) = n;
    if (n != old) {
        char* sub = self + 0x6B0;
        if (n >= 0) {
            {
                CSDLIB_RCPtr_CSDLIB_CScene t(sub, tab[n], D_00814460, 1);
                CSDLIB_RCPtrAbs_Construct2(&t, 0);
            }
            func_002B9A10(*(void**)(self + 0x52C), D_00814460, 1);
            func_002C5C30(D_00814498[0], 0, 0, 0);
        } else {
            {
                CSDLIB_RCPtr_CSDLIB_CScene t(sub, tab[0], D_00814458, 3);
                CSDLIB_RCPtrAbs_Construct2(&t, 0);
            }
            {
                CSDLIB_RCPtr_CSDLIB_CScene t(sub, tab[1], D_00814458, 3);
                CSDLIB_RCPtrAbs_Construct2(&t, 0);
            }
            func_002B9A10(*(void**)(self + 0x52C), D_00814468, 1);
        }
    }
    return n;
}
