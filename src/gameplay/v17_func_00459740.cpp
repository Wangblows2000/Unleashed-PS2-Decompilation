/*
 * func_00459740 -- SLUS_218.46, 0x00459740, 832 bytes. Names are placeholders.
 * Per-frame update: optional event objects (vtable 0x00850390), ramps +0x44 and
 * decrements +0x1C down to -90, fades a sound handle (+0x70, level +0x104) through the
 * singleton at 0x00874A00 (guard 0x00872C2C, pointer 0x00873264).
 */
#include "common.h"
extern "C" char D_00874A00[];
extern "C" char D_00897CF0[];
extern "C" char* D_00873264;
extern "C" s8 D_00872C2C;
extern "C" void func_002C2510(void* p);
extern "C" void func_002C2570(void* p);
extern "C" void func_00539F80(void* o, void (*d)(void*), void* chain);
extern "C" char D_007FBC50[];
extern "C" char D_007FBBE0[];
extern "C" char D_007FBD98[];
extern "C" char D_007FBDA0[];
extern "C" char D_007FBC48[];
extern "C" f32 D_0087225C;
extern "C" f32 D_008709B0;
extern "C" f32 D_00872258;
extern "C" f32 D_00872260;
extern "C" void func_00681230(void* k, const char* s);
extern "C" s32 func_00217440(void* o, void* k, void* d);
extern "C" s32 func_002173B0(void* o, void* k);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" s32 func_00217A50(void* o, void* s);
extern "C" void func_002178B0(void* o, void* s);
extern "C" void func_00217920(void* o, void* s);
extern "C" void func_0045AEA0(void* p);
extern "C" void MoveUpDownScenes_PlayIdle(void* p);
extern "C" void func_00458790(void* p, int a);
extern "C" s32 func_002C5C30(int a, int b, int c, int d);
extern "C" void func_002C5080(void* p, int h, int v);
extern "C" void func_004591C0(void* p, f32 a, f32 b);

static inline char* inst() {
    if (D_00873264 == 0) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, func_002C2570, D_00897CF0);
            D_00872C2C = 1;
        }
        D_00873264 = D_00874A00;
    }
    return D_00873264;
}

static inline void setvol(int h, int v) {
    char* m = inst();
    if (m && *(u8*)m && *(void**)(m + 4)) func_002C5080(*(void**)(m + 4), h, v);
}

struct K { char pad[0x20]; K(const char* s) { func_00681230(this, s); } };
struct Bs { Bs(void* o, void* k, void* d) { func_002194A0(this, o, k, d, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* o, void* k, void* d) : Bs(o, k, d) {} virtual void v0(); char pad[0x4]; };

struct P { char pad[0xF0]; void* fF0; };
struct S {
    char pad0[0x1C];
    f32 f1C;
    char pad20[0x24];
    f32 f44;
    char pad48[0x28];
    s32 h70;
    char pad74[0x90];
    s32 f104;
    P* p108;
};

extern "C" void func_00459740(S* s) {
    K k(D_007FBC50);
    if (func_00217440(s->p108->fF0, &k, D_007FBBE0)) {
        CSDLIB_RCPtr_CSDLIB_CScene a(s->p108->fF0, &k, D_007FBD98);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    } else if (func_002173B0(s->p108->fF0, &k)) {
        CSDLIB_RCPtr_CSDLIB_CScene a(s->p108->fF0, &k, D_007FBDA0);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    f32 old = s->f1C;
    s->f44 = s->f44 + D_0087225C * D_008709B0;
    f32 lim = D_00872258 - D_00872260;
    if (s->f44 > lim) s->f44 = lim;
    s->f1C = s->f1C - (s->f44 + D_00872260);
    if (s->f1C <= -90.0f) {
        s->f1C = -90.0f;
        if (!func_00217A50(s->p108->fF0, D_007FBC50)) {
            func_002178B0(s->p108->fF0, D_007FBC50);
            func_0045AEA0(s);
            MoveUpDownScenes_PlayIdle(s);
            func_00458790(s, 0);
            return;
        }
    }
    if (s->h70 < 0) {
        s->h70 = func_002C5C30(0x2C04A9, 0x10, 1, 0);
        s->f104 = 0;
        setvol(s->h70, s->f104);
    } else {
        if (s->f104 < 100) {
            s->f104 += 5;
            if (s->f104 > 100) s->f104 = 100;
        }
        setvol(s->h70, s->f104);
    }
    func_004591C0(s, s->f1C, old);
    func_00217920(s->p108->fF0, D_007FBC48);
}
