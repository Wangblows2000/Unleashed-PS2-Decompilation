#include "common.h"
extern "C" {
void func_000DCC90(void* t, void* s);
void func_00312420(void* t, s8 c);
void func_00232C20(void* t, void* s);
void func_000D2760(void* t, int f);
void func_00217920(void* p, void* s);
void func_002194A0(void* d, void* s, void* a, void* b, int n);
void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
}
extern "C" const u8 D_00871C14 __attribute__((section(".sdata")));
extern char D_007F03E8[]; extern char D_007F0400[]; extern char D_007EFED8[];
extern char D_007F0448[]; extern char D_007F0450[]; extern char D_007F0458[]; extern char D_007F0468[];
struct S16 { u32 w0; char c[4]; u32 p; };
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
static inline void run(const CSDLIB_RCPtr_CSDLIB_CScene& a) { CSDLIB_RCPtrAbs_Construct2((void*)&a, 0); }
#define CSTR(t) ((t.w0 & 1) ? (void*)t.p : (void*)((char*)&t + 1))
extern "C" void CockpitHud_PlayVitalMpOpen(char* self) {
    if (D_00871C14) {
        run(CSDLIB_RCPtr_CSDLIB_CScene(*(void**)(self + 0x86C), D_007F03E8, D_007EFED8));
        func_00217920(*(void**)(self + 0x86C), D_007F03E8);
        if (*(u8*)(self + 0xBA4)) {
            run(CSDLIB_RCPtr_CSDLIB_CScene(*(void**)(self + 0x86C), D_007F0400, D_007EFED8));
            func_00217920(*(void**)(self + 0x86C), D_007F0400);
        }
    } else {
        S16 t;
            func_000DCC90(&t, D_007F0448);
        func_00312420(&t, (s8)(*(int*)(self + 0xB8C) + 0x30));
        func_00232C20(&t, D_007F0450);
        func_00312420(&t, (s8)(*(int*)(self + 0xB90) + 0x30));
        func_00217920(*(void**)(self + 0x86C), D_007F03E8);
        run(CSDLIB_RCPtr_CSDLIB_CScene(*(void**)(self + 0x86C), D_007F03E8, CSTR(t)));
        if (*(u8*)(self + 0xBA4)) {
            func_00217920(*(void**)(self + 0x86C), D_007F0400);
            run(CSDLIB_RCPtr_CSDLIB_CScene(*(void**)(self + 0x86C), D_007F0400, CSTR(t)));
        }
        func_000D2760(&t, -1);
    }
    run(CSDLIB_RCPtr_CSDLIB_CScene(*(void**)(self + 0x86C), D_007F0458, D_007EFED8));
    run(CSDLIB_RCPtr_CSDLIB_CScene(*(void**)(self + 0x86C), D_007F0468, D_007EFED8));
}
/* CockpitHud_PlayVitalMpOpen was func_003A3DE0 (address 0x003A3DE0); evidence: analysis/naming/names.csv */
