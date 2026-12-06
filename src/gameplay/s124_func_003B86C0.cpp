#include "common.h"
extern "C" char D_007F18F0[], D_007F1970[], D_007F1880[];
extern "C" void func_000DCC90(void* t, void* s);
extern "C" void func_00312420(void* t, s8 c);
extern "C" void func_000D2760(void* t, int f);
extern "C" void func_004458D0(void*);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct S16 { u32 w0; char c[4]; u32 p; };
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
#define CSTR(t) ((t.w0 & 1) ? (void*)t.p : (void*)((char*)&t + 1))
extern "C" void func_003B86C0(char* self) {
    unsigned i = 0;
    do {
        S16 t;
        func_000DCC90(&t, D_007F18F0);
        func_00312420(&t, (s8)(i + 0x31));
        if (i == *(unsigned*)(self + 0xD1C)) {
            { CSDLIB_RCPtr_CSDLIB_CScene a(*(void**)(self + 0x874), CSTR(t), D_007F1970); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
            func_004458D0(self);
        } else {
            { CSDLIB_RCPtr_CSDLIB_CScene a(*(void**)(self + 0x874), CSTR(t), D_007F1880); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
        }
        func_000D2760(&t, -1);
        i++;
    } while (i < 3);
}
