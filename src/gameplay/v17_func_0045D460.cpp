/*
 * func_0045D460 -- SLUS_218.46, 0x0045D460, 836 bytes. Names are placeholders.
 * Scans the 18-entry table at 0x00765780 (0x14-byte entries) for entries of the given
 * mode whose threshold is reached, unlocks their ids once (bit mask at +0x100), stores the
 * result through func_0042D050/0042D0B0/0042D110 and posts events (vtable 0x00850390).
 */
#include "common.h"
struct E { u32 thr; u32 type; s32 val; u16 ids[2]; u16 arg[2]; };
extern "C" E D_00765780[];
extern "C" char* D_00872F48;
extern "C" s32 D_00872304;
extern "C" char D_007FBEF0[];
extern "C" char D_007FBF00[];
extern "C" char D_007FBF10[];
extern "C" char D_007FBDE0[];
extern "C" char D_007FBC60[];
extern "C" char D_007FBE00[];
extern "C" void* func_00364F90();
extern "C" s32 func_0036CAC0(void* p, int id);
extern "C" void func_00369F60(void* p, u16 id);
extern "C" void func_001EE0A0(void* p, int a, int b);
extern "C" s32* func_0042D050();
extern "C" s32* func_0042D0B0();
extern "C" s32* func_0042D110();
extern "C" void func_00218A70(void* o, void* a, void* b, int n);
extern "C" void func_00681230(void* k, const char* s, int n);
extern "C" void func_002194A0(void* d, void* s, void* a, const void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);

struct K { char pad[0x28]; K(const char* s, int n) { func_00681230(this, s, n); } };
struct Bs { Bs(void* o, void* k, const void* d) { func_002194A0(this, o, k, d, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* o, void* k, const void* d) : Bs(o, k, d) {} virtual void v0(); char pad[0x4]; };

struct P { char pad[0xF0]; void* fF0; };
struct S {
    char pad0[0x18];
    f32 f18;
    char pad1C[0xE4];
    u32 f100;
    char pad104[4];
    P* f108;
};

extern "C" void func_0045D460(S* s, int mode) {
    u8 cnt = 0;
    s32 val = 0;
    for (u32 i = 0; i < 18; i++) {
        E* e = &D_00765780[i];
        u32 t = e->type;
        if (t >= 3) t = 3;
        if (t != mode) continue;
        if ((f32)e->thr <= s->f18) {
            cnt++;
            if (mode == 3) val = e->val;
            else val = e->val + 1;
            u32 bit = 1 << i;
            if (!(s->f100 & bit) && e->ids[0] > 0) {
                for (int j = 0; j < 2; j++) {
                    u16* id = &e->ids[j];
                    int n = *id;
                    if (n <= 0) break;
                    if (!func_0036CAC0(func_00364F90(), n)) {
                        func_00369F60(func_00364F90(), *id);
                        func_001EE0A0(D_00872F48, 0xB, e->arg[j]);
                    }
                }
                s->f100 |= bit;
            }
        }
    }
    switch (mode) {
    case 0: func_0042D050()[0] = val; break;
    case 1: func_0042D0B0()[3] = val; break;
    case 2: func_0042D110()[0] = val; break;
    case 3: func_0042D110()[1] = val; break;
    default: func_0042D110()[1] = val; break;
    }
    switch (mode) {
    case 0: func_00218A70(s->f108->fF0, D_007FBEF0, D_007FBDE0, cnt); break;
    case 1: func_00218A70(s->f108->fF0, D_007FBF00, D_007FBDE0, cnt); break;
    case 2: func_00218A70(s->f108->fF0, D_007FBF10, D_007FBDE0, cnt); break;
    case 3:
    default:
        for (u32 n = 0; n < cnt; n++) {
            K k(D_007FBC60, n + D_00872304);
            CSDLIB_RCPtr_CSDLIB_CScene ev(s->f108->fF0, &k, D_007FBE00);
            CSDLIB_RCPtrAbs_Construct2(&ev, 0);
        }
        break;
    }
}
