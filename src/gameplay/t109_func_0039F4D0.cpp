#include "common.h"
extern "C" char D_007EFF68[], D_007EFF50[], D_007EFED0[], D_007EFED8[], D_007EFEE8[];
struct Str { u32 f; u32 g; char* p; };
extern "C" void func_000DCC90(Str* s, char* t);
extern "C" void func_00312420(Str* s, char c);
extern "C" void func_000D2760(Str* s, int f);
extern "C" int func_00217440(void* m, char* a, char* b);
extern "C" void func_00217920(void* m, char* a);
extern "C" void func_002178B0(void* m, char* a);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, char* a, char* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, char* a, char* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
struct S87C { char pad[0x87C]; void* m; };
static inline char* cs(Str* s) { return (s->f & 1) ? s->p : (char*)s + 1; }
static inline bool any(S87C* o) {
    for (u32 i = 0; i < 3; i++) {
        Str s;
        func_000DCC90(&s, D_007EFF68);
        func_00312420(&s, (char)(i + '1'));
        if (!func_00217440(o->m, cs(&s), D_007EFED0)) {
            func_000D2760(&s, -1);
            return true;
        }
        func_000D2760(&s, -1);
    }
    return false;
}
extern "C" void func_0039F4D0(S87C* o) {
    Str s;
    if (any(o)) {
        func_00217920(o->m, D_007EFF50);
        CSDLIB_RCPtr_CSDLIB_CScene x(o->m, D_007EFF50, D_007EFEE8);
        CSDLIB_RCPtrAbs_Construct2(&x, 0);
    } else {
        func_00217920(o->m, D_007EFF50);
        CSDLIB_RCPtr_CSDLIB_CScene x(o->m, D_007EFF50, D_007EFED8);
        CSDLIB_RCPtrAbs_Construct2(&x, 0);
    }
    for (u32 i = 0; i < 3; i++) {
        func_000DCC90(&s, D_007EFF68);
        func_00312420(&s, (char)(i + '1'));
        {
            CSDLIB_RCPtr_CSDLIB_CScene y(o->m, cs(&s), D_007EFED0);
            CSDLIB_RCPtrAbs_Construct2(&y, 0);
        }
        func_002178B0(o->m, cs(&s));
        func_000D2760(&s, -1);
    }
}
