#include "common.h"
extern "C" char D_007F8700[];
extern "C" char D_007F8708[];
extern "C" char D_007F8720[];
extern "C" char D_007F8730[];
extern "C" char D_007F8740[];
extern "C" char D_007F8748[];
extern "C" u8 D_00872030;
extern "C" s32 func_00217530(void* a, const char* b, const char* c);
extern "C" s32 func_00217440(void* a, const char* b, const char* c);
extern "C" void func_002194A0(void* d, void* a, const char* b, const char* c, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00423FE0(void* s);
struct Bs { Bs(void* a, const char* b, const char* c) { func_002194A0(this, a, b, c, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* a, const char* b, const char* c) : Bs(a, b, c) {} virtual void v0(); char pad[0x4]; };
struct T { char pad[0x68]; void* f68; };
struct O { char pad[8]; s32 f8; char pad2[0xC]; T* f18; };
extern "C" void func_00423140(O* s) {
    const char* names[3] = { D_007F8720, D_007F8730, 0 };
    for (s32 i = 0; names[i]; i++) {
        const char* n = names[i];
        if (func_00217530(s->f18->f68, n, D_007F8708)) {
            if (D_00872030) {
                if (i == s->f8) {
                    if (!func_00217440(s->f18->f68, n, D_007F8740)) {
                        CSDLIB_RCPtr_CSDLIB_CScene a(s->f18->f68, n, D_007F8748);
                        CSDLIB_RCPtrAbs_Construct2(&a, 0);
                    }
                } else {
                    CSDLIB_RCPtr_CSDLIB_CScene b(s->f18->f68, n, D_007F8700);
                    CSDLIB_RCPtrAbs_Construct2(&b, 0);
                }
            } else {
                func_00423FE0(s);
            }
        }
    }
}
