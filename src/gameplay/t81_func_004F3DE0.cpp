#include "common.h"
extern "C" {
extern u8* D_00873264;
extern s8 D_00872C2C;
extern u8 D_00874A00[];
extern u8 D_008989A0[];
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* o, void* d, void* m);
void func_002C5000(s32 a, s32 b, s32 c, s32 d);
}
static inline u8* Mgr() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_008989A0);
            D_00872C2C = 1;
        }
        D_00873264 = D_00874A00;
    }
    return D_00873264;
}
struct E { s32 a; s32 b; };
struct O { u8 pad[0x330]; E e[1]; };
static inline E* Find(O* o, s32 k) {
    for (s32 i = 0; i < 1; i++) {
        E* p = &o->e[i];
        if (k == o->e[i].a) return p;
    }
    return 0;
}
static inline void Rel(E* e) {
    s32 h = e->b;
    if (h != -1) {
        u8* m = Mgr();
        if (m && m[0] && *(s32*)(m + 4)) {
            func_002C5000(*(s32*)(m + 4), h, -1, -1);
        }
    }
    e->b = -1;
    e->a = -1;
}
extern "C" void func_004F3DE0(O* o, s32 f) {
    if (f == 0) {
        E* e = Find(o, o->e[0].a);
        if (e) Rel(e);
    }
}
