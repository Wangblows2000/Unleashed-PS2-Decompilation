#include "common.h"
extern "C" char* D_00872CC0;
extern "C" char D_00872C34;
extern "C" char D_00874C40[];
extern "C" char D_00890F80[];
extern "C" void* D_0087307C;
extern "C" char D_007F0A98[], D_007F0AA8[], D_007F0B80[];
extern "C" void func_000E1670(char*);
extern "C" void func_000E16E0();
extern "C" void func_00539F80(char*, void*, char*);
extern "C" char* func_000E19A0(char*);
extern "C" void func_002167F0(void* p, f32 t);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a) { func_002194A0(this, s, a, D_007F0B80, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a) : Bs(s, a) {} virtual void v0(); char pad[0x4]; };
struct S {
    char pad[0x628]; char o628[0xA2C - 0x628]; s32 nA2C; char pA30[4];
    u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1;
    bool busy() { if (b2 || b3) return true; return false; }
};
extern "C" void func_00445C80(S* s);
extern "C" void func_003ADA30(S* s) {
    if (s->nA2C < 0) return;
    if (s->busy()) return;
    if (D_00872CC0 == 0) {
        if (D_00872C34 == 0) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, (void*)func_000E16E0, D_00890F80);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    s32 f = *(s32*)(func_000E19A0(D_00872CC0) + 8);
    if ((f & 1) || (f & 4)) {
        func_002167F0(D_0087307C, 24.5f);
        switch (s->nA2C) {
        case 0: {
            CSDLIB_RCPtr_CSDLIB_CScene a(s->o628, D_007F0A98);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
            s->b2 = 1;
            break;
        }
        case 1: {
            CSDLIB_RCPtr_CSDLIB_CScene a(s->o628, D_007F0AA8);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
            s->b3 = 1;
            break;
        }
        default:
            return;
        }
        func_00445C80(s);
    }
}
