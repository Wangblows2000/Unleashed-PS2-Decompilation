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
extern "C" char D_007F0668[], D_007EFED8[], D_007F0A48[];
extern "C" unsigned func_003B4B80(void*);
struct Glb { char pad[0x34]; int f34; };
extern Glb* D_00872F48;
extern "C" void func_003B4C50(char* self) {
    if (!D_00872F48->f34) {
        S16 t;
        S16 t2;
        unsigned n = func_003B4B80(self);
        unsigned i = 0;
        for (; i < n; i++) {
            func_000DCC90(&t, D_007F0668);
            func_00312420(&t, (s8)(i + 0x31));
            func_00217920(*(void**)(self + 0x86C), CSTR(t));
            if (*(u8*)(self + 0xAE0)) {
                CSDLIB_RCPtr_CSDLIB_CScene a(*(void**)(self + 0x86C), CSTR(t), D_007F0A48);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
            } else {
                CSDLIB_RCPtr_CSDLIB_CScene a(*(void**)(self + 0x86C), CSTR(t), D_007EFED8);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
            }
            func_000D2760(&t, -1);
        }
        for (; i < *(unsigned*)(self + 0xAFC); i++) {
            
            func_000DCC90(&t2, D_007F0668);
            func_00312420(&t2, (s8)(i + 0x31));
            func_002178B0(*(void**)(self + 0x86C), CSTR(t2));
            func_000D2760(&t2, -1);
        }
    }
}
