#include "common.h"
extern "C" {
void func_000DCC90(void* t, void* s);
void func_00312420(void* t, s8 c);
void func_000D2760(void* t, int f);
int func_002173B0(void* a, void* b);
int func_00217440(void* a, void* b, void* c);
void func_00217990(void* a, void* b, void* c);
void func_00217920(void* a, void* b);
void func_002178B0(void* a, void* b);
void func_002194A0(void* d, void* s, void* a, void* b, int n);
void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
}
struct S16 { u32 w0; char c[4]; u32 p; };
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
#define CSTR(t) ((t.w0 & 1) ? (void*)t.p : (void*)((char*)&t + 1))
extern "C" char D_007F0470[], D_007F0638[], D_007F0658[], D_007F1110[], D_007F1118[];
extern "C" void func_003B4930(char* self) {
    if (func_002173B0(*(void**)(self + 0x86C), D_007F0638)) {
        for (unsigned i = 0; i < 4; i++) {
            S16 t;
            func_000DCC90(&t, D_007F0470);
            func_00312420(&t, (s8)(i + 0x30));
            if (func_00217440(*(void**)(self + 0x86C), D_007F0638, CSTR(t))) {
                int d = *(int*)(self + 0xAF4) - *(int*)(self + 0xAF8);
                S16 u;
                func_000DCC90(&u, D_007F1110);
                func_00312420(&u, (s8)(d + 0x30));
                { CSDLIB_RCPtr_CSDLIB_CScene a(*(void**)(self + 0x86C), D_007F0638, CSTR(u)); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
                { CSDLIB_RCPtr_CSDLIB_CScene a(*(void**)(self + 0x86C), D_007F0658, CSTR(u)); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
                func_000D2760(&u, -1);
                func_00217990(*(void**)(self + 0x86C), D_007F0638, D_007F1118);
                func_000D2760(&t, -1);
                break;
            }
            func_000D2760(&t, -1);
        }
    }
}
