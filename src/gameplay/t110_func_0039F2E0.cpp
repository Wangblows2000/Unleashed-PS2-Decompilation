#include "common.h"
extern "C" char D_007EFF30[], D_007EFED0[], D_007EFF50[], D_007EFEE8[], D_007EFED8[];
extern "C" void func_000DCC90(void* t, void* s);
extern "C" void func_00312420(void* t, s8 c);
extern "C" void func_000D2760(void* t, int f);
extern "C" s32 func_00217440(void*, void*, void*);
extern "C" void func_00217920(void*, void*);
extern "C" void func_002178B0(void*, void*);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct S16 { u32 w0; char c[4]; u32 p; };
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
#define CSTR(t) ((t.w0 & 1) ? (void*)t.p : (void*)((char*)&t + 1))
static inline bool any(char* self) {
    for (u32 i = 0; i < 8; i++) {
        S16 t;
        func_000DCC90(&t, D_007EFF30);
        func_00312420(&t, (s8)(i + 0x31));
        if (func_00217440(self + 0x7C4, CSTR(t), D_007EFED0) == 0) {
            func_000D2760(&t, -1);
            return true;
        }
        func_000D2760(&t, -1);
    }
    return false;
}
extern "C" void func_0039F2E0(char* self) {
    S16 t;
    self[0xB88] = 0;
    if (any(self)) {
        func_00217920(self + 0x7C4, D_007EFF50);
        { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x7C4, D_007EFF50, D_007EFEE8); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
    } else {
        func_00217920(self + 0x7C4, D_007EFF50);
        { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x7C4, D_007EFF50, D_007EFED8); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
    }
    for (u32 i = 0; i < 8; i++) {
        func_000DCC90(&t, D_007EFF30);
        func_00312420(&t, (s8)(i + 0x31));
        { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x7C4, CSTR(t), D_007EFED0); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
        func_002178B0(self + 0x7C4, CSTR(t));
        func_000D2760(&t, -1);
    }
}
