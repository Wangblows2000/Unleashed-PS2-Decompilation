#include "common.h"
extern "C" {
extern void* D_00873234;
extern s8 D_008743CC;
extern u8 D_0099FD80[];
extern u8 D_0099FD68[];
extern u8 D_0099D560[];
extern u8 D_007C2DE0[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
}
inline void* GetMgr2_009909A0() {
    if (!D_00873234) {
        if (!D_008743CC) {
            func_002AF3C0(D_0099FD80);
            func_00539F80(D_0099FD80, (void*)func_002AF400, D_0099FD68);
            D_008743CC = 1;
        }
        D_00873234 = D_0099FD80;
    }
    return D_00873234;
}
struct Q_009909A0 { u8 b[0x40]; };
struct U_009909A0 { u8 u0[0x4D0]; u8 u4D0[0xC4]; s32 u594; };
struct T_009909A0 { u8 u0[0x5C]; s32 u5C; };
extern "C" U_009909A0* func_00164070(T_009909A0*);
extern "C" void func_001FA490(Q_009909A0*, void*);
extern "C" void func_0039CCF0(s32, void*, Q_009909A0*, void*);
extern "C" void func_002AFBD0(void*, s32);
extern "C" s32 func_002AF780(void*, s32, Q_009909A0*, s32, s32);
extern "C" void func_002AFA30(void*, s32, Q_009909A0*);
extern "C" void func_009909A0(T_009909A0* t, s32 mode) {
    U_009909A0* u = func_00164070(t);
    if (mode == 2) {
        if (t->u5C != -1) {
            func_002AFBD0(GetMgr2_009909A0(), t->u5C);
            t->u5C = -1;
        }
    } else {
        Q_009909A0 q;
        func_001FA490(&q, D_007C2DE0);
        func_0039CCF0(u->u594, D_0099D560, &q, u->u4D0);
        if (mode == 0) {
            if (t->u5C == -1) func_002AFBD0(GetMgr2_009909A0(), t->u5C);
            t->u5C = func_002AF780(GetMgr2_009909A0(), 0x79, &q, 0, 0);
        } else if (mode == 1) {
            if (t->u5C != -1) func_002AFA30(GetMgr2_009909A0(), t->u5C, &q);
        }
    }
}
