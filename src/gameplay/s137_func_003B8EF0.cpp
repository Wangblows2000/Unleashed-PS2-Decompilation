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
extern "C" char D_007F18B0[], D_007F1938[], D_007F1870[], D_007F1888[], D_007F18F0[], D_007F1948[], D_007F1958[];
extern "C" u8 D_0087F7B0[];
extern "C" int func_0010D330(void*);
extern "C" int func_001ED7D0(void*, int, int);
extern void* D_00872F48;
extern "C" void func_003B8EF0(char* self) {
    if (func_002173B0(*(void**)(self + 0x874), D_007F18B0)) {
        if (func_0010D330(D_0087F7B0)) {
            if (!func_00217440(*(void**)(self + 0x874), D_007F18B0, D_007F1938)) goto E;
            goto L;
        } else if (!func_001ED7D0(D_00872F48, 0, 0)) {
            if (!func_00217440(*(void**)(self + 0x874), D_007F18B0, D_007F1938)) goto E;
            goto L;
        } else {
            if (!func_00217440(*(void**)(self + 0x874), D_007F18B0, D_007F1938)) goto E;
        }
        L: func_002178B0(*(void**)(self + 0x874), D_007F18B0);
    }
    E:
    if (func_002173B0(*(void**)(self + 0x874), D_007F1870)) {
        if (func_00217440(*(void**)(self + 0x874), D_007F1870, D_007F1888)) func_002178B0(*(void**)(self + 0x874), D_007F1870);
    }
    unsigned i = 0;
    do {
        S16 t;
        func_000DCC90(&t, D_007F18F0);
        func_00312420(&t, (s8)(i + 0x31));
        if (func_002173B0(*(void**)(self + 0x874), CSTR(t))) {
            if (func_00217440(*(void**)(self + 0x874), CSTR(t), D_007F1948) || func_00217440(*(void**)(self + 0x874), CSTR(t), D_007F1958))
                func_002178B0(*(void**)(self + 0x874), CSTR(t));
        }
        func_000D2760(&t, -1);
        i++;
    } while (i < 3);
}
