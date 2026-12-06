#include "common.h"
extern "C" {
void func_000E1670(void* p);
void func_00539F80(void* p, void* a, void* b);
void func_000E16E0();
char* func_000E19A0(void* p);
void func_000DCC90(void* t, void* s);
void func_00312420(void* t, s8 c);
void func_000D2760(void* t, int f);
void func_00445A00(void*);
void func_003B87D0(void*);
void func_002C5C30(int, int, int, int);
void func_002194A0(void* d, void* s, void* a, void* b, int n);
void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
}
extern u8 D_00874C40[]; extern u8 D_00890FC0[];
extern void* D_00872CC0;
extern s8 D_00872C34;
extern char D_007F18F0[]; extern char D_007F1968[];
struct S16 { u32 w0; char c[4]; u32 p; };
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
#define CSTR(t) ((t.w0 & 1) ? (void*)t.p : (void*)((char*)&t + 1))
extern "C" void func_003B83E0(char* self) {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, (void*)func_000E16E0, D_00890FC0);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    char* s0 = func_000E19A0(D_00872CC0);
    if (*(u32*)(s0 + 8) & 1) {
        S16 t;
        func_000DCC90(&t, D_007F18F0);
        int v = *(int*)(self + 0xD1C);
        if (v >= 0) {
            func_00312420(&t, (s8)(v + 0x31));
            { CSDLIB_RCPtr_CSDLIB_CScene a(*(void**)(self + 0x874), CSTR(t), D_007F1968); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
            func_00445A00(self);
            *(u8*)(self + 0xD2C) = 1;
        }
        func_000D2760(&t, -1);
    }
    if (*(u32*)(s0 + 8) & 4) func_003B87D0(self);
    if (*(u32*)(s0 + 8) & 2) {
        func_003B87D0(self);
        func_002C5C30(0x2203A9, 0x10, 1, 0);
    }
}
