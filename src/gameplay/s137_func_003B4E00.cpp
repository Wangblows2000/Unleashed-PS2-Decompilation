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
extern "C" char D_007F0668[], D_007EFED8[], D_007EFEE8[], D_007F0A48[];
extern "C" int func_003B4B80(void*);
extern "C" void func_00445700(void*);
extern "C" void func_003B4C50(void*);
extern "C" void func_003B4E00(char* self) {
    for (unsigned i = 0; i < *(unsigned*)(self + 0xAFC); i++) {
        S16 t;
        func_000DCC90(&t, D_007F0668);
        func_00312420(&t, (s8)(i + 0x31));
        if (func_002173B0(*(void**)(self + 0x86C), CSTR(t))) {
            if (func_00217440(*(void**)(self + 0x86C), CSTR(t), D_007EFED8) || func_00217440(*(void**)(self + 0x86C), CSTR(t), D_007EFEE8)) {
                CSDLIB_RCPtr_CSDLIB_CScene a(*(void**)(self + 0x86C), CSTR(t), D_007EFEE8);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
            }
            if (func_00217440(*(void**)(self + 0x86C), CSTR(t), D_007F0A48)) {
                CSDLIB_RCPtr_CSDLIB_CScene a(*(void**)(self + 0x86C), CSTR(t), D_007F0A48);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
            }
        }
        func_000D2760(&t, -1);
    }
    unsigned v = func_003B4B80(self);
    unsigned old = *(unsigned*)(self + 0xB04);
    if (old != v) {
        if (old < v) func_00445700(self);
        *(unsigned*)(self + 0xB04) = v;
        func_003B4C50(self);
    }
}
