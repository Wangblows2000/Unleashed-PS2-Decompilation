#include "common.h"
/* Protothread-style state machine; the resume labels are source line numbers of the original. */
#define YIELD(L) do { yf = 0; s->lc = L; case L: if (yf == 0) return 1; } while (0)
struct S { char pad0[0x14]; u16 lc; char p102[0x102 - 0x16]; u8 m102; char p3C0[0x3C0 - 0x103]; struct { char b[4]; } m3C0; char p3EC[0x3EC - 0x3C4]; struct { char b[4]; } m3EC; char p404[0x404 - 0x3F0]; struct { char b[4]; } m404; char p430[0x430 - 0x408]; struct { char b[4]; } m430; char p684[0x684 - 0x434]; struct { char b[4]; } m684; char p6B0[0x6B0 - 0x688]; struct { char b[4]; } m6B0; char p6CC[0x6CC - 0x6B4]; struct { char b[4]; } m6CC; char p6F8[0x6F8 - 0x6D0]; struct { char b[4]; } m6F8; char p724[0x724 - 0x6FC]; struct { char b[4]; } m724; };
extern "C" char D_008165A0[];
extern "C" char D_008165B0[];
extern "C" char D_008165C0[];
extern "C" char D_008165E0[];
extern "C" char D_00816600[];
extern "C" char D_00816620[];
extern "C" void* D_00872F48;
extern "C" void* func_00364F90();
extern "C" s32 func_003653E0(void* p);
extern "C" s32 func_00216E60(void* p);
extern "C" s32 func_000FD720(void* p);
extern "C" s32 func_000FD610(void* p);
extern "C" void func_000FD460(void* p, s32 a, s32 b, s32 c, s32 d);
extern "C" void func_0050A5C0(S* s, void* p);
extern "C" void func_004BE340(S* s);
extern "C" s32 func_004BE400(S* s);
extern "C" void func_004BE470(S* s, void* p);
extern "C" void func_003E8700(S* s);
extern "C" void func_003E8750(S* s);
extern "C" s32 func_003E87A0(S* s);
extern "C" s32 func_003E87F0(S* s);
extern "C" void func_003E88A0(S* s, void* p);
extern "C" void func_003E8840(S* s, void* p);
extern "C" void func_002178B0(void* m, char* n);
extern "C" void* func_001ED970(void* p);
extern "C" void func_003B7E20(void* p);
extern "C" void func_0050A6D0(S* s);
extern "C" void func_0050B770(S* s);
inline bool ready(S* s) {
    if (func_000FD610(&s->m684) && func_000FD720(&s->m684) && func_000FD610(&s->m6CC) && func_000FD720(&s->m6CC)) return true;
    return false;
}
extern "C" s32 func_0050AC30(S* s) {
    if (func_003653E0(func_00364F90()) != 5 && func_003653E0(func_00364F90()) != 6) return 0;
    char yf = 1;
    switch (s->lc) {
    case 0:
        if (!func_00216E60(&s->m6B0)) {
            if (func_003653E0(func_00364F90()) == 3) {
                if (!func_000FD720(&s->m684)) func_000FD460(&s->m684, 0x16, 9, 0, 0);
                if (!func_000FD720(&s->m6CC)) func_000FD460(&s->m6CC, 0x25, 0xB, 0, 0);
            } else {
                if (!func_000FD720(&s->m684)) func_000FD460(&s->m684, 0x16, 0xB, 0, 0);
                if (!func_000FD720(&s->m6CC)) func_000FD460(&s->m6CC, 0x25, 0xB, 0, 0);
            }
            while (!ready(s)) {
                YIELD(0x40F);
            }
            func_0050A5C0(s, &s->m684);
        }
        if (!func_00216E60(&s->m724)) {
            func_004BE340(s);
            while (!func_004BE400(s)) {
                YIELD(0x419);
            }
            func_004BE470(s, &s->m6F8);
        }
        if (!func_00216E60(&s->m3EC)) {
            func_003E8700(s);
            func_003E8750(s);
            while (!func_003E87A0(s)) {
                YIELD(0x424);
            }
            while (!func_003E87F0(s)) {
                YIELD(0x425);
            }
            func_003E88A0(s, &s->m3C0);
            func_003E8840(s, &s->m404);
            func_002178B0(&s->m3EC, D_008165A0);
            func_002178B0(&s->m430, D_008165B0);
            func_002178B0(&s->m430, D_008165A0);
        } else {
            func_002178B0(&s->m3EC, D_008165A0);
            func_002178B0(&s->m430, D_008165B0);
            func_002178B0(&s->m430, D_008165A0);
        }
        func_002178B0(&s->m430, D_008165C0);
        func_002178B0(&s->m430, D_008165E0);
        func_002178B0(&s->m430, D_00816600);
        func_002178B0(&s->m430, D_00816620);
        func_003B7E20(func_001ED970(D_00872F48));
        func_0050A6D0(s);
        s->m102 = 1;
        while (1) {
            func_0050B770(s);
            YIELD(0x445);
        }
    }
    yf = 0;
    s->lc = 0;
    return 3;
}
