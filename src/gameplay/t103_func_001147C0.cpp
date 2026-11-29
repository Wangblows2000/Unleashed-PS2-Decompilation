#include "common.h"
extern "C" char* D_00873234;
extern "C" char D_00872CEC;
extern "C" char D_0087C600[];
extern "C" char D_0087FBB0[];
extern "C" void func_002AF3C0(char*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(char*, void*, char*);
extern "C" s32 func_002AF860(char* m, s32 id);
extern "C" s32 func_002AF780(char* m, s32 a, void* b, s32 c, s32 d);
extern "C" s32 func_00680488();
struct S { char p0[8]; s32 n8; s32 nC; s32 n10; char p14[0xC]; char x20[0x70 - 0x20]; s32 n70; f32 f74; f32 f78; f32 f7C; };
inline char* Inst() {
    if (D_00873234 == 0) {
        if (D_00872CEC == 0) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, (void*)func_002AF400, D_0087FBB0);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
extern "C" void func_001147C0(S* s, s32 unused, s32 c, f32 dt) {
    if (s->n8 == 0x7FFFFFFF) return;
    s32 go = 0;
    if (s->n70 == 0) {
        if (!(u8)func_002AF860(Inst(), s->n8)) go = 1;
    } else if (s->n70 == 1) {
        if (s->n10 == 0) return;
        s->f74 = s->f74 - dt;
        if (s->f74 <= 0.0f) {
            go = 1;
            s->f74 = s->f78 + s->f7C * (4.656612873077393e-10f * (f32)func_00680488());
        }
    }
    if (go) {
        s->n8 = func_002AF780(Inst(), s->nC, s->x20, c, s->n10 != 0);
    }
}
