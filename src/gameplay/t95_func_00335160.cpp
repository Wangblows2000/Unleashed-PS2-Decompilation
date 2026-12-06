#include "common.h"
struct Self { char pad[0x8C]; f32 f8C; char p90[0xB0 - 0x90]; f32 fB0; char pB4[0xD8 - 0xB4]; s32 nD8; char pDC[0x1A4 - 0xDC]; char sub[4]; };
extern "C" s32 D_0087F7C4[];
extern "C" char D_007D5060[];
extern "C" char D_007D51A0[];
extern "C" char D_007D4FB0[];
extern "C" s32 func_002173B0(void*, void*);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern "C" void func_003343C0(Self* s);
extern "C" f32 func_00332690(Self* s);
extern "C" void func_00217920(void*, void*);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b, int n) { func_002194A0(this, s, a, b, n); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b, int n) : Bs(s, a, b, n) {} virtual void v0(); char pad[0x4]; };
static inline bool chk(Self* s) {
    f32 t;
    if (D_0087F7C4[0] == 0) t = s->fB0;
    else t = s->f8C;
    if (t <= 0.0f) return true;
    if (func_00332690(s) < t) return true;
    return false;
}
extern "C" void func_00335160(Self* s) {
    switch (s->nD8) {
    case 0:
        if (func_002173B0(s->sub, D_007D5060)) {
            s32* p = &s->nD8;
            if (*p >= 0) *p = *p + 1;
            func_002C5C30(0x1303A9, 0x10, 1, 0);
        }
        break;
    case 1:
        func_003343C0(s);
        break;
    case 2: {
        if (chk(s)) {
            func_00217920(s->sub, D_007D51A0);
            CSDLIB_RCPtr_CSDLIB_CScene l(s->sub, D_007D51A0, D_007D4FB0, 1);
            CSDLIB_RCPtrAbs_Construct2(&l, 0);
            func_002C5C30(0x1503A9, 0x10, 1, 0);
        }
        s32* p = &s->nD8;
        if (*p >= 0) *p = *p + 1;
        break;
    }
    }
}
