#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32 id, void* m, s32 a, s32 b);
extern "C" s32 func_002AF860(void* mgr, s32 h);
extern "C" void func_002AFC80(void* mgr, s32 h);
extern "C" void func_002AFA30(void* mgr, s32 h, void* m);
extern void* D_00873234;
extern s8 D_008743CC;
extern u8 D_0099FD80[];
extern u8 D_0099FD68[];
static inline void* Mgr() {
    if (!D_00873234) {
        if (!D_008743CC) {
            func_002AF3C0(D_0099FD80);
            __register_global_object(D_0099FD80, (void*)func_002AF400, D_0099FD68);
            D_008743CC = 1;
        }
        D_00873234 = D_0099FD80;
    }
    return D_00873234;
}
struct M { u8 b[0x40]; };
struct S { u8 p0[0x4D0]; u8 u4D0[0x594 - 0x4D0]; void* p594; u8 p598[0x9F8 - 0x598]; s32 w9F8; u8 p9FC[0x118C - 0x9FC]; u8 u118C[4]; };
extern "C" void func_00988E30(S*, void*, s32, s32);
extern "C" void func_0039CCF0(void*, const char*, M*, void*);
extern "C" void func_001F9EC0(M*, s32);
extern "C" void func_001F9F50(M*, s32);
extern "C" char D_0099D560[];
extern f32 D_00872AF8;
extern "C" void func_00987A70(S* s, s32 mode) {
    if (mode == 0 && s->w9F8 >= 0) {
        if (!func_002AF860(Mgr(), s->w9F8)) s->w9F8 = -1;
    }
    if (mode == 2) {
        if (s->w9F8 != -1) {
            func_00988E30(s, s->u118C, 0, 0);
            func_002AFC80(Mgr(), s->w9F8);
        }
    } else if (mode == 3) {
        if (s->w9F8 != -1) func_002AFC80(Mgr(), s->w9F8);
    } else {
        M m;
        func_0039CCF0(s->p594, D_0099D560, &m, s->u4D0);
        func_001F9EC0(&m, (s32)(182.04445f * D_00872AF8));
        func_001F9F50(&m, 0x8000);
        if (mode == 0) {
            if (s->w9F8 == -1) {
                func_00988E30(s, s->u118C, 0, 0);
                s->w9F8 = func_002AF780(Mgr(), 0x7B, &m, 0, 0);
            }
        } else if (mode == 1) {
            if (s->w9F8 != -1) {
                if (func_002AF860(Mgr(), s->w9F8)) func_002AFA30(Mgr(), s->w9F8, &m);
                else s->w9F8 = -1;
            }
        }
    }
}
