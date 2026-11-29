#include "common.h"
extern "C" {
extern void* D_00873234;
extern s8 D_00872CEC;
extern u8 D_0087C600[];
extern u8 D_00898170[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002AFBD0(void* m, s32 id);
void func_0023AF90(void* o, s32 a, s32 b);
}
static inline void* Mgr() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, (void*)func_002AF400, D_00898170);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
struct Snd { char p0[0x420]; s32 x420; s32 x424; char p428[0x438 - 0x428]; s32 x438; s32 x43C; };
struct Elem { char p0[0x5C]; Snd* snd; };
struct Self { char p0[0xC]; Elem** arr; u32 n; char p14[0x28 - 0x14]; Snd* snd; char p2C[4]; s32 x30; s32 x34; };
static inline void StopSnd(Snd* o) {
    o->x424 = 2;
    func_0023AF90(o, o->x420, 0);
    if (o->x438 >= 0) {
        func_002AFBD0(Mgr(), o->x438);
        o->x438 = -1;
    }
    if (o->x43C >= 0) {
        func_002AFBD0(Mgr(), o->x43C);
        o->x43C = -1;
    }
}
extern "C" void func_0048D690(Self* s) {
    s->x30 = -1;
    s->x34 = -1;
    for (u32 i = 0; i < s->n; i++) {
        Snd* o = s->arr[i]->snd;
        if (o) StopSnd(o);
    }
    Snd* o = s->snd;
    if (o) StopSnd(o);
}
