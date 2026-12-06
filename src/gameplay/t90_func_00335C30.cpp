#include "common.h"
extern "C" char D_007D4FB0[];
extern "C" char D_007D4FB8[];
extern "C" char D_007D5210[];
struct CD_000D2760 {
    u32 w0;
    s32 n;
    char* p;
    CD_000D2760(const CD_000D2760&);
    ~CD_000D2760();
    const char* c_str() { return (w0 & 1) ? p : (char*)this + 1; }
};
struct O_00335C30 { char p0[0x5C]; u32 n5C; char p60[0xB6 - 0x60]; u8 bB6; char pB7[0x1BC - 0xB7]; char m1BC[4]; };
extern "C" CD_000D2760 func_00332790(O_00335C30* self, u32 i);
extern "C" s32 func_00217440(void* a, const char* s, const char* t);
extern "C" void func_00217920(void* a, const char* s);
extern "C" void func_002194A0(void* d, void* s, const char* a, const char* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, const char* t, const char* u) { func_002194A0(this, s, t, u, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, const char* t, const char* u) : Bs(s, t, u) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_00335C30(O_00335C30* s) {
    u32 n = s->n5C;
    for (u32 i = 0; i < n; i++) {
        CD_000D2760 name(func_00332790(s, i));
        if (!func_00217440(s->m1BC, name.c_str(), D_007D4FB8)) {
            if (i < s->bB6) {
                CSDLIB_RCPtr_CSDLIB_CScene l(s->m1BC, name.c_str(), D_007D5210);
                CSDLIB_RCPtrAbs_Construct2(&l, 0);
            } else {
                CSDLIB_RCPtr_CSDLIB_CScene l(s->m1BC, name.c_str(), D_007D4FB0);
                CSDLIB_RCPtrAbs_Construct2(&l, 0);
            }
        }
        func_00217920(s->m1BC, name.c_str());
    }
}
