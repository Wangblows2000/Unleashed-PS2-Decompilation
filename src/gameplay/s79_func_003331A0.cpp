#include "common.h"
extern "C" int func_0010D300(void*);
extern "C" void func_00332AC0(void*, void*, int);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00217920(void*, void*);
extern "C" void func_000D2760(void*, int);
extern "C" char D_007D4FB0[];
extern "C" char D_0087F7B0[];
struct Str { u32 flags; char b[4]; char* p; };
struct Bs { Bs(void* s, void* a) { func_002194A0(this, s, a, D_007D4FB0, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a) : Bs(s, a) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003331A0(char* self, int f) {
    if (func_0010D300(D_0087F7B0) && f) return;
    Str st;
    func_00332AC0(&st, self, f);
    {
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x1A4, (st.flags & 1) ? (void*)st.p : (void*)((char*)&st + 1));
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    func_00217920(self + 0x1A4, (st.flags & 1) ? (void*)st.p : (void*)((char*)&st + 1));
    func_000D2760(&st, -1);
}
