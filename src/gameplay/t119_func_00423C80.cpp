#include "common.h"
extern "C" char D_007F8710[], D_007F8720[], D_007F8730[], D_007F8760[], D_007F8770[], D_007F8780[], D_007F8790[], D_007F87A0[];
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
struct Obj { char p0[4]; u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 p5[3]; s32 m8; char pC[0xC]; char* m18; };
#define PLAY(a, b) { CSDLIB_RCPtr_CSDLIB_CScene o(*(void**)(self->m18 + 0x68), a, b); CSDLIB_RCPtrAbs_Construct2(&o, 0); }
extern "C" void func_00423C80(Obj* self) {
    PLAY(D_007F8710, D_007F8770)
    PLAY(D_007F8780, D_007F8790)
    PLAY(D_007F8760, D_007F8770)
    if (self->m8 == 0) {
        PLAY(D_007F8720, D_007F87A0)
        PLAY(D_007F8730, D_007F8770)
    } else {
        PLAY(D_007F8730, D_007F87A0)
        PLAY(D_007F8720, D_007F8770)
    }
    if (self->b2) {
        PLAY(D_007F8730, D_007F8770)
        PLAY(D_007F8720, D_007F8770)
    }
}
