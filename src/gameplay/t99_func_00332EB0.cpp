#include "common.h"
extern "C" char D_007D5050[];
extern "C" char D_007D50A0[];
extern "C" char D_007D5090[];
extern "C" char D_007D50B0[];
extern "C" char D_007D50C0[];
extern "C" char D_007D50E0[];
extern "C" char D_007D50D0[];
extern "C" char D_007D50F0[];
extern "C" char D_007D4FB8[];
extern "C" char D_007D4FB0[];
extern "C" char D_007D5080[];
extern "C" char D_0087F7B0[];
extern "C" s32 func_00217440(void*, const char*, const char*);
extern "C" void func_002194A0(void* d, void* s, const char* a, const char* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_003331A0(void*, s32);
extern "C" s32 func_0010D300(void*);
extern "C" void func_002178B0(void*, const char*);
struct Bs { Bs(void* s, const char* a) { func_002194A0(this, s, a, D_007D4FB0, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, const char* a) : Bs(s, a) {} virtual void v0(); char pad[0x4]; };
struct S33 { char pad[0x9A]; u8 b9A; char pad9b[0x1A4 - 0x9B]; char m1A4[4]; };
extern "C" void func_00332EB0(S33* self) {
    const char* tab[9] = {D_007D5050, D_007D50A0, D_007D5090, D_007D50B0, D_007D50C0, D_007D50E0, D_007D50D0, D_007D50F0, 0};
    s32 i;
    const char* s;
    for (i = 0; (s = tab[i]) != 0; i++) {
        if (!func_00217440(self->m1A4, s, D_007D4FB8)) {
            CSDLIB_RCPtr_CSDLIB_CScene a(self->m1A4, s);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
        }
    }
    if (func_00217440(self->m1A4, D_007D5080, 0)) {
        CSDLIB_RCPtr_CSDLIB_CScene b(self->m1A4, D_007D5080);
        CSDLIB_RCPtrAbs_Construct2(&b, 0);
    }
    s32 f = (self->b9A & 1) != 0;
    if (f) func_003331A0(self, 0);
    if (func_0010D300(D_0087F7B0)) {
        func_002178B0(self->m1A4, D_007D50A0);
        func_002178B0(self->m1A4, D_007D50B0);
        func_002178B0(self->m1A4, D_007D50E0);
        func_002178B0(self->m1A4, D_007D50F0);
    }
}
