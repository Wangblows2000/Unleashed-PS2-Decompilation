#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32 id, void* m, s32 a, s32 b);
extern void* D_00873234;
extern s8 D_008742D4;
extern u8 D_0099FE70[];
extern u8 D_009A0140[];
static inline void* T16Mgr() {
    if (!D_00873234) {
        if (!D_008742D4) {
            func_002AF3C0(D_0099FE70);
            __register_global_object(D_0099FE70, (void*)func_002AF400, D_009A0140);
            D_008742D4 = 1;
        }
        D_00873234 = D_0099FE70;
    }
    return D_00873234;
}
struct M { u8 b[0x40]; };
struct Slot { s32 a; s32 b; };
static inline Slot* T16Find(Slot* p) {
    if (!p) return 0;
    for (u32 j = 0; j < 13; j++) {
        Slot* e = &p[j];
        if (e->a < 0) return e;
    }
    return 0;
}
extern "C" s32 func_009875B0(void* s, s32 id, M* out);
extern "C" void func_001FA090(M* m, f32 x, f32 y, f32 z);
struct T16O0E00 { u8 p0[0xF1C]; Slot* uf1c; };
extern "C" void func_00990E00(T16O0E00* s) {
    s32 tbl[7] = { 8, 0x2F, 0x30, 9, 0xA, 0xB, 0xC };
    if (s->uf1c) {
        for (u32 i = 0; i < 7; i++) {
            Slot* e = T16Find(s->uf1c);
            if (e) {
                s32 id = tbl[i];
                M m;
                func_009875B0(s, id, &m);
                func_001FA090(&m, 5.0f, 5.0f, 5.0f);
                e->b = id;
                e->a = func_002AF780(T16Mgr(), 0x86, &m, 0, 0);
            }
        }
    }
}
