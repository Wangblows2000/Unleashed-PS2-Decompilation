#include "common.h"
struct S1E { char pad[0x10E8]; f32 f10E8; f32 f10EC; char pad2[4]; u8 m10F4[0x28]; u32 m111C; s32 m1120; s32 m1124; };
extern void* D_00872F48;
extern "C" {
s32 func_001856C0(S1E* s, s32 n);
void func_001856E0(S1E* s, s32 n);
void func_001E4FE0(S1E* s, s32 a, f32 f, s32 b);
s32 func_001E5490(S1E* s);
void func_001E55A0(S1E* s);
void* func_001ED970(void* p);
void func_0039ED10(void* p, f32 f, s32 n);
void func_001E5620(S1E* s, f32 f);
void func_0067ECC8(void* p, s32 c, s32 n);
}
extern "C" void func_001E51D0(S1E* s, f32* dt) {
    if (func_001856C0(s, 0x5B)) {
        f32 old = s->f10EC;
        s->f10EC = old + *dt;
        if (old <= 1.0f && s->f10EC >= 1.0f && s->m1124 != 3) {
            func_001E4FE0(s, 3, 1.5f, 1);
        }
    }
    if (!func_001E5490(s)) return;
    if (s->m1124 == 3 && func_001E5490(s) && s->m1124 == 3) {
        f32 t = s->f10E8 - *dt;
        s->f10E8 = t;
        if (t <= 0.0f && s->m1124 == 3) {
            func_001E55A0(s);
            func_0039ED10(func_001ED970(D_00872F48), 1000.0f, 1);
            func_001E5620(s, 10.0f);
            s->f10E8 = 0.0f;
            s->f10EC = 0.0f;
            s->f10EC = 10.0f;
        }
    }
    if (s->m1124 == 2 && func_001E5490(s) && s->m1124 == 2 && !func_001856C0(s, 0x4C)) {
        f32 t = s->f10E8 - *dt;
        s->f10E8 = t;
        if (t <= 0.0f && s->m1124 == 2) {
            if (s->m111C >= 2) {
                func_001E55A0(s);
                u32 n = s->m111C - 1;
                f32 k = 10.0f * (f32)n;
                func_0039ED10(func_001ED970(D_00872F48), 100.0f * k, n);
                func_001E5620(s, k);
            }
            s->m111C = 0;
            func_0067ECC8(s->m10F4, 0, 0x28);
            s->m1120 = 0;
            func_001856E0(s, 0x4C);
        }
    }
}
