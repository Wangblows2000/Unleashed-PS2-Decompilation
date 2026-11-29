#include "common.h"
extern "C" {
extern void* D_00873234;
extern s8 D_00874350;
extern u8 D_009A6450[];
extern u8 D_009A67B8[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* o, void* d, void* m);
s32 func_002AF780(void* m, s32 id, void* mat, s32 a, s32 b);
void func_002AFC50(void* m, s32 id);
void func_001FA490(void* d, const void* s);
}
static inline void* Mgr2() {
    if (!D_00873234) {
        if (!D_00874350) {
            func_002AF3C0(D_009A6450);
            func_00539F80(D_009A6450, (void*)func_002AF400, D_009A67B8);
            D_00874350 = 1;
        }
        D_00873234 = D_009A6450;
    }
    return D_00873234;
}
struct M { u8 b[0x40]; };
struct S {
    u8 p0[0xC0]; M uC0;
    u8 p100[0x208 - 0x100]; s32 u208; s32 u20C; s32 u210;
    u8 p214[0x254 - 0x214]; u8 u254;
};
extern "C" void func_009972F0(S* s, s32 a, s32 b, s32 c);
extern "C" void func_0023B040(S* s, s32 a, M* m);
extern "C" void func_0023B070(S* s, s32 a, s32 b);
extern "C" void func_0023B100(S* s, s32 a, s32 b, s32 c);
extern "C" void func_009972A0(S* s);
extern "C" void func_00996BB0(S* s) {
    M m;
    func_001FA490(&m, &s->uC0);
    func_002AF780(Mgr2(), 0x8E, &m, 0, 1);
    func_009972F0(s, 0x81FAE, 0, -1);
    func_002AFC50(Mgr2(), s->u210);
    s->u210 = -1;
    func_0023B040(s, s->u208, &s->uC0);
    func_0023B070(s, s->u208, 1);
    func_0023B100(s, 1, s->u208, 0);
    func_009972A0(s);
    s->u254 = 1;
}
