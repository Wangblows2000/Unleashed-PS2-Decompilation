#include "common.h"
extern "C" void func_002194A0(void* d, void* s, const char* a, const char* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, const char* a, const char* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, const char* a, const char* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" char D_007F0A58[], D_007F0A68[], D_007F0A78[], D_007F0A88[], D_007F0A98[], D_007F0AA8[];
extern "C" char D_007EFEE8[], D_007EFED8[], D_007F0A90[], D_007F0AB8[], D_007F0AC0[];
extern "C" int func_00217440(void* a, const char* n, const char* m);
extern "C" void func_00217920(void* a, const char* n);
struct St { s32 a, b; void* p8; };
extern "C" St* D_00873264;
extern "C" s8 D_00872C2C;
extern "C" St D_00874A00;
extern "C" char D_00890F70[];
extern "C" void func_002C2510(St* s);
extern "C" void func_002C2570(St* s);
extern "C" void* __register_global_object(void* o, void* d, void* n);
extern "C" void func_002C18D0(void* p, int n);
static inline St* Get() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(&D_00874A00);
            __register_global_object(&D_00874A00, (void*)func_002C2570, D_00890F70);
            D_00872C2C = 1;
        }
        D_00873264 = &D_00874A00;
    }
    return D_00873264;
}
struct S { char pad[0x5E4]; char m5E4[0x44]; char m628[0xA2C - 0x628]; s32 xA2C; char pad2[4]; bool fA34 : 1; };
static inline void Play(void* a, const char* n, const char* m) { CSDLIB_RCPtr_CSDLIB_CScene t(a, n, m); CSDLIB_RCPtrAbs_Construct2(&t, 0); }
extern "C" void func_003AD2F0(S* s) {
    const char* a[] = { D_007F0A58, D_007F0A68, D_007F0A78, D_007F0A88, 0 };
    for (int i = 0; a[i]; i++) {
        if (!func_00217440(s->m628, a[i], D_007EFEE8)) Play(s->m628, a[i], D_007EFEE8);
    }
    if (!func_00217440(s->m5E4, D_007F0A90, D_007EFEE8)) Play(s->m5E4, D_007F0A90, D_007EFEE8);
    const char* b[] = { D_007F0A98, D_007F0AA8, 0 };
    for (int i = 0; b[i]; i++) {
        func_00217920(s->m628, b[i]);
        if (i == s->xA2C) Play(s->m628, b[i], D_007F0AB8);
        else Play(s->m628, b[i], D_007EFED8);
    }
    Play(s->m628, D_007F0AC0, D_007EFED8);
    func_00217920(s->m628, D_007F0AC0);
    s->fA34 = true;
    if (Get()->p8) func_002C18D0(Get()->p8, 1);
}
