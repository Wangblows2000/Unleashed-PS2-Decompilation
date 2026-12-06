#include "common.h"
extern "C" char D_00802D40[];
extern "C" char D_00802D50[];
extern "C" char D_00802D78[];
extern "C" char D_00802EC8[];
extern "C" char D_00803060[];
extern "C" char D_00803090[];
extern "C" char D_00803098[];
extern "C" char D_008030A0[];
extern "C" s16 D_00802D20[];
extern "C" void func_002194A0(void* d, void* s, const char* a, const char* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, const char* n, const char* m, int k) { func_002194A0(this, s, n, m, k); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, const char* n, const char* m, int k) : Bs(s, n, m, k) {} virtual void v0(); char pad[0x4]; };
struct S {
    char pad0[0x1CC]; char m1CC[0x444]; u8 b610; u8 b611; char pad612[0x664 - 0x612];
    s16 h664; s16 h666; s16 h668; s16 h66A; s16 h66C; char pad66E[0x678 - 0x66E]; s16 h678;
    char pad67A[0x682 - 0x67A]; s16 h682;
};
extern "C" s32 func_00217440(void*, const char*, const char*);
extern "C" s32 func_00217530(void*, const char*, const char*);
extern "C" f32 func_002181F0(void*, const char*);
extern "C" f32 func_00218290(void*, const char*);
extern "C" void func_00218A70(void*, const char*, const char*, s32);
extern "C" void func_00217600(void*, const char*, f32);
extern "C" void func_00681230(char*, const char*, ...);
extern "C" void* func_00420340();
extern "C" void* func_00420540(void*);
extern "C" s32 func_0041FE80(void*, s32, u16);
extern "C" s32 func_004B79B0(S*, char*);
extern "C" void func_004BA3B0(S*);
static inline s16 abs16(s16 x) { return x < 0 ? -x : x; }
extern "C" void func_004B7C60(S* s) {
    if (!s->b611) return;
    if (func_00217440(s->m1CC, D_00802D40, D_00802D50)) {
        f32 a = func_002181F0(s->m1CC, D_00802D40);
        if (a >= 0.5f * func_00218290(s->m1CC, D_00802D40)) {
            func_00218A70(s->m1CC, D_00802D40, D_00802D78, s->h678);
        }
        if (func_00217530(s->m1CC, D_00802D40, D_00802D50)) {
            CSDLIB_RCPtr_CSDLIB_CScene t(s->m1CC, D_00802D40, D_00802EC8, 1);
            CSDLIB_RCPtrAbs_Construct2(&t, 0);
        }
    }
    for (s32 i = 0; i < 12; i++) {
        char buf[0x10];
        func_00681230(buf, D_00803060, i + 1);
        void* p = func_00420540(func_00420340());
        s16 d = D_00802D20[s->h678] - s->h664;
        if (d < 0) d = -d;
        s32 r = func_0041FE80(p, s->h678, i + d * 12);
        if (func_004B79B0(s, buf)) {
            if (r == 0) {
                if (!func_00217440(s->m1CC, buf, D_00803090)) {
                    CSDLIB_RCPtr_CSDLIB_CScene t(s->m1CC, buf, D_00803090, 3);
                    CSDLIB_RCPtrAbs_Construct2(&t, 0);
                    s->h682++;
                }
            } else if (r == 1) {
                if (!func_00217440(s->m1CC, buf, D_00803098)) {
                    CSDLIB_RCPtr_CSDLIB_CScene t(s->m1CC, buf, D_00803098, 1);
                    CSDLIB_RCPtrAbs_Construct2(&t, 0);
                    func_004BA3B0(s);
                }
                s->h682++;
            } else if (r == 2 || r == 3) {
                if (!func_00217440(s->m1CC, buf, D_008030A0)) {
                    CSDLIB_RCPtr_CSDLIB_CScene t(s->m1CC, buf, D_008030A0, 1);
                    CSDLIB_RCPtrAbs_Construct2(&t, 0);
                    func_00217600(s->m1CC, buf, 0.0f);
                    s->h682++;
                }
            }
        }
    }
    if (s->h682 < 12) return;
    s->b611 = 0;
    s->b610 = 1;
    if (s->h666 >= 0) s->h668 = s->h66A = -1;
    if (s->h66A >= 0) s->h66C = s->h666 = -1;
    s->h682 = 0;
}
