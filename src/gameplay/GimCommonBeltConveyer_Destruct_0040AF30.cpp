#include "common.h"
struct P40 { s32 a; s32 b; };
struct Snd40 { u8 b0; char pad[3]; void* p4; };
struct T40AF30 {
    char pad0[0x1C];
    void* vt1C;
    char pad20[0x48 - 0x20];
    void* vt48;
    char pad4C[0x328 - 0x4C];
    P40 arr[1];
};
extern "C" u8 D_00857DC0[];
extern "C" u8 D_00857DF0[];
extern "C" Snd40* D_00873264;
extern "C" s8 D_00872C2C;
extern "C" char D_00874A00[];
extern "C" char D_00892020[];
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570(void*, s32);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_002C5000(void*, s32, s32, s32);
extern "C" void func_0040BD10(void*);
extern "C" void func_0040BBA0(void*);
extern "C" void func_0040B650(void*);
extern "C" void func_003D8580(void*, s32);
extern "C" void func_005396D0(void*, void*, u32, u32);
extern "C" void NNTexList_Destruct(void*, s32);
extern "C" void NNModel_Destruct(void*, s32);
extern "C" void Gimmick_Destruct(void*, s32);
extern "C" void func_000D6BF0(void*);
static inline Snd40* sndinst() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_00892020);
            D_00872C2C = 1;
        }
        D_00873264 = (Snd40*)D_00874A00;
    }
    return D_00873264;
}
static inline P40* findp(T40AF30* s, s32 key) {
    for (s32 i = 0; i < 1; i++) {
        P40* p = &s->arr[i];
        if (key == p->a) return p;
    }
    return 0;
}
static inline void stopsnd(s32 h) {
    if (h != -1) {
        Snd40* p = sndinst();
        if (p && p->b0 && p->p4) func_002C5000(p->p4, h, -1, -1);
    }
}
extern "C" T40AF30* GimCommonBeltConveyer_Destruct(T40AF30* s, s16 flag) {
    if (s) {
        s->vt1C = D_00857DC0;
        s->vt48 = D_00857DF0;
        func_0040BD10(s);
        func_0040BBA0(s);
        func_0040B650(s);
        if (s->arr) {
            P40* f = findp(s, s->arr[0].a);
            if (f) {
                stopsnd(f->b);
                f->b = -1;
                f->a = -1;
            }
        }
        func_005396D0((char*)s + 0x258, (void*)func_003D8580, 0x10, 3);
        func_005396D0((char*)s + 0x210, (void*)NNTexList_Destruct, 0x18, 3);
        func_005396D0((char*)s + 0x1B0, (void*)NNModel_Destruct, 0x20, 3);
        Gimmick_Destruct(s, 0);
        if (flag > 0) func_000D6BF0(s);
    }
    return s;
}
/* GimCommonBeltConveyer_Destruct was func_0040AF30 (address 0x0040AF30); evidence: analysis/naming/names.csv */
