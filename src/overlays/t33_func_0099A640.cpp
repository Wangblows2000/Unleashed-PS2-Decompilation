#include "common.h"
struct E { void* p; s32 t; void* q; s32 r; };
struct H { s32 id; s32 cue; s32 kind; };
struct S {
    u8 p0[0x59C]; E e[3]; u8 p1[0x5DC - 0x5CC]; s32 u5DC; u8 p2[0x670 - 0x5E0]; s32 u670; s32 u674; H h[3];
};
extern "C" u8 D_0099FD80[];
extern "C" u8 D_009A00A0[];
extern s8 D_008743CC;
extern void* D_00873234;
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400(void*, s32);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_002AFBD0(void*, s32);
extern "C" void func_0023B100(S*, s32, void*, s32);
extern "C" void func_0023B0A0(S*, s32);
extern "C" void func_0099AA40(S*, H*, s32, s32);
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
extern "C" void func_0099A640(S* s) {
    if (s->u670 == 0) return;
    for (u32 i = 1; i < 3; i++) {
        if (s->e[i].t > 0) {
            if (--s->e[i].t == 0) {
                func_0023B100(s, 0, s->e[i].q, 0);
                s->e[i].t = -1;
                if (s->e[i].r != -1) {
                    func_002AFBD0(inst(), s->e[i].r);
                    s->e[i].r = -1;
                }
            }
        }
    }
    u32 j;
    for (j = 1; j < 3; j++) {
        if (s->e[j].t != -1) break;
    }
    if (j == 3) {
        if (s->u5DC != 0) {
            func_002AFBD0(inst(), s->u5DC);
            s->u5DC = 0;
        }
        s->u670 = 0;
        s->u674 = 0;
        func_0099AA40(s, &s->h[0], 2, 0);
        func_0099AA40(s, &s->h[2], 2, 0);
        for (u32 k = 0; k < 3; k++) {
            func_0023B100(s, 0, s->e[k].q, 0);
            s->e[k].t = -1;
        }
        func_0023B0A0(s, 0);
    }
}
