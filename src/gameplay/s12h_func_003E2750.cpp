#include "common.h"
extern "C" char D_007F4A50[];
extern "C" char D_007F4A60[];
extern "C" char D_007F4980[];
extern "C" char D_007F4BF0[];
extern "C" char D_007F4BA0[];
extern "C" char D_007F4BB0[];
extern "C" char D_007F48F0[];
extern "C" char D_007F48C0[];
extern "C" char D_007F48B0[];
extern "C" char D_007F4B90[];
extern "C" char D_007F4C18[];
extern "C" u8 D_00871F4C;
extern "C" f32 D_00871F48;
extern "C" void func_002194A0(void* d, void* m, char* a, char* b, s32 n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, s32 f);
extern "C" s32 func_002173B0(void* m, char* n);
extern "C" s32 func_00217440(void* m, char* n, char* k);
extern "C" s32 func_00217530(void* m, char* n, char* k);
extern "C" void func_002178B0(void* m, char* n);
extern "C" void func_00217920(void* m, char* n);
extern "C" void func_00217E20(void* m, char* a, char* b, f32 x, f32 y);
extern "C" void func_00681230(char* buf, char* fmt, ...);
struct S;
extern "C" void func_003DE680(S* s);
extern "C" void func_003DE940(S* s);
extern "C" void WmWindow_UpdatePageInput(S* s);
extern "C" void func_003DE1D0(S* s);
extern "C" void func_003E21F0(S* s);
extern "C" void func_003E2520(S* s);
extern "C" void func_003E2610(S* s);
extern "C" void func_003DEFE0(S* s);
extern "C" void func_003E3DC0(S* s, s32 a);
extern "C" void func_003E45E0(S* s, s32 a);
struct S { char pad0[0x4FC]; char m[0x904 - 0x4FC]; u8 b904; char pad905[0x92C - 0x905]; u32 u92C; };
struct Bs { Bs(void* m, char* a, char* b) { func_002194A0(this, m, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* m, char* a, char* b) : Bs(m, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003E2750(S* s) {
    if (s->b904) func_003DE680(s);
    func_003DE940(s);
    {
        char* a[3] = { D_007F4A50, D_007F4A60, 0 };
        if (func_002173B0(s->m, D_007F4BA0)) {
            for (s32 i = 0; a[i]; i++) {
                if (func_00217440(s->m, D_007F4BA0, a[i])) {
                    CSDLIB_RCPtr_CSDLIB_CScene o(s->m, D_007F4BA0, a[0]);
                    CSDLIB_RCPtrAbs_Construct2(&o, 0);
                }
            }
        }
    }
    {
        char* a[3] = { D_007F4A50, D_007F4A60, 0 };
        if (func_002173B0(s->m, D_007F4BB0)) {
            for (s32 i = 0; a[i]; i++) {
                if (func_00217440(s->m, D_007F4BB0, a[i])) {
                    CSDLIB_RCPtr_CSDLIB_CScene o(s->m, D_007F4BB0, a[0]);
                    CSDLIB_RCPtrAbs_Construct2(&o, 0);
                }
            }
        }
    }
    WmWindow_UpdatePageInput(s);
    func_003DE1D0(s);
    func_003E21F0(s);
    char* b[3] = { D_007F4BA0, D_007F4BB0, 0 };
    char buf[0x28];
    char* c[4] = { D_007F4A50, D_007F4980, D_007F4BF0, 0 };
    for (s32 j = 0; b[j]; j++) {
        for (s32 k = 0; c[k]; k++) {
            if (func_00217530(s->m, b[j], c[k])) {
                CSDLIB_RCPtr_CSDLIB_CScene o(s->m, b[j], c[0]);
                CSDLIB_RCPtrAbs_Construct2(&o, 0);
            }
        }
    }
    func_003E2520(s);
    for (u32 i = 4; i < 8; i++) {
        func_00681230(buf, D_007F48F0, D_007F48C0, i + 1);
        if (func_002173B0(s->m, buf) || D_00871F4C) func_002178B0(s->m, buf); else func_00217920(s->m, buf);
        func_00681230(buf, D_007F48F0, D_007F48B0, i + 1);
        if (func_002173B0(s->m, buf) || D_00871F4C) func_002178B0(s->m, buf); else func_00217920(s->m, buf);
    }
    func_003E2610(s);
    f32 r = 4.0f / (f32)s->u92C;
    if (r > 1.0f) r = 1.0f; else if (r < 0.0f) r = 0.0f;
    func_00217E20(s->m, D_007F4B90, D_007F4C18, -1.0f, r * D_00871F48);
    func_003DEFE0(s);
    func_003E3DC0(s, 1);
    func_003E45E0(s, 1);
}
