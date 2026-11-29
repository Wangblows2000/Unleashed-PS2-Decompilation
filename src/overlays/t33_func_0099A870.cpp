#include "common.h"
struct T { f32 w; f32 h; s32 u8; s32 uC; void* name; };
struct E { void* p; s32 u4; void* q; void* r; };
struct S { u8 p0[0x4D0]; u8 u4D0[0x59C - 0x4D0]; E e[3]; s32 u5CC; };
extern "C" T D_0099F340[];
extern "C" u8 D_0099FD80[];
extern "C" u8 D_009A00A0[];
extern s8 D_008743CC;
extern void* D_00873234;
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400(void*, s32);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void* func_002AF780(void*, s32, void*, s32, s32);
extern "C" void func_00279180(S*);
extern "C" void func_0023B100(S*, s32, void*, s32);
static inline void* inst() {
    if (D_00873234 == 0) {
        if (D_008743CC == 0) {
            func_002AF3C0(D_0099FD80);
            func_00539F80(D_0099FD80, (void*)func_002AF400, D_009A00A0);
            D_008743CC = 1;
        }
        D_00873234 = D_0099FD80;
    }
    return D_00873234;
}
extern "C" void func_0099A870(S* s, s32 mode) {
    s->u5CC = mode;
    if (mode == 0) {
        func_0023B100(s, 1, s->e[0].q, 0);
        for (u32 i = 1; i < 3; i++) func_0023B100(s, 0, s->e[i].q, 0);
    } else if (mode == 1) {
        func_0023B100(s, 0, s->e[0].q, 0);
        for (u32 i = 1; i < 3; i++) {
            func_0023B100(s, 1, s->e[i].q, 0);
            func_00279180(s);
            s->e[i].r = func_002AF780(inst(), D_0099F340[i].uC, s->u4D0, 0, 0);
        }
        func_002AF780(inst(), 0xE6, s->u4D0, 0, 1);
    }
}
