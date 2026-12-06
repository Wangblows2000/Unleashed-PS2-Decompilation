#include "common.h"
struct CO_00990B00_00991A50 {
    char pad[12];
    CO_00990B00_00991A50(s32 a);
};
struct M { u8 b[64]; };
struct CVector_MORAY { f32 x, y, z; virtual ~CVector_MORAY() {} };
extern "C" CVector_MORAY func_00984220(void*, const CVector_MORAY*);
struct S {
    u8 p0[0x4D0]; M u4D0; u8 p510[0x5B0 - 0x510]; s32 u5B0; u8 p5B4[0x5D4 - 0x5B4]; char* u5D4;
    u8 p5D8[0x600 - 0x5D8]; u8 u600[0x10]; u8 p610[0x638 - 0x610]; s32 u638; s32 u63C; s32 u640; s32 u644; s32 u648; s32 u64C; u8 p650[0x654 - 0x650]; s32 u654; s32 u658;
};
extern "C" void func_00991A50(void*, s32);
extern "C" char* func_00552A30(void*, int, int);
extern "C" char* hkpSphereShape_Construct(char*, f32);
extern "C" s32 func_0023AD70(S*, CO_00990B00_00991A50*, char*, s32, void*);
extern "C" void func_0023B070(S*, s32, s32);
extern "C" void func_0023B100(S*, s32, s32, s32);
extern "C" void func_00994BD0(S*, s32, s32, s32);
extern "C" void func_001FA490(M*, const void*);
extern "C" void func_001FA0D0(M*, f32, f32, f32);
extern "C" void func_002AFA30(void*, s32, M*);
extern "C" void func_002AFBD0(void*, s32);
extern "C" void func_002AFC50(void*, s32);
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" s32 func_002AF780(void*, s32, void*, s32, s32);
extern "C" void* D_00872F58;
extern "C" s32 D_009A42F8[];
extern "C" void* D_00873234;
extern "C" s8 D_00874350;
extern "C" u8 D_009A6450[];
extern "C" u8 D_009A64E0[];
static inline void* inst() {
    if (D_00873234 == 0) {
        if (D_00874350 == 0) {
            func_002AF3C0(D_009A6450);
            func_00539F80(D_009A6450, (void*)func_002AF400, D_009A64E0);
            D_00874350 = 1;
        }
        D_00873234 = D_009A6450;
    }
    return D_00873234;
}
static inline void hlp(S* s) {
    M m;
    func_001FA490(&m, &s->u4D0);
    func_001FA0D0(&m, 0.0f, 1.05f, 0.0f);
    func_002AFA30(inst(), s->u644, &m);
    CO_00990B00_00991A50 a(D_009A42F8[0]);
    s->u63C = func_0023AD70(s, &a, s->u5D4, s->u5B0, &m);
    func_00991A50(&a, -1);
    func_0023B070(s, s->u63C, 1);
    func_0023B100(s, 1, s->u63C, 0);
}
extern "C" void func_00994870(S* s, const CVector_MORAY* p) {
    if (s->u654 == 1) return;
    s->u648 = func_002AF780(inst(), 0x8D, &s->u4D0, 0, 1);
    func_00994BD0(s, 0x81FAE, 0, -1);
    func_002AFBD0(inst(), s->u640);
    s->u640 = -1;
    func_002AFC50(inst(), s->u644);
    s->u644 = -1;
    func_0023B100(s, 0, s->u638, 0);
    char* q = func_00552A30(D_00872F58, 0x20, 0x26);
    *(s16*)(q + 4) = 0x20;
    if (q) q = hkpSphereShape_Construct(q, 2.1f);
    s->u5D4 = q;
    hlp(s);
    s->u654 = 1;
    s->u658 = 1;
    s->u64C = 0;
    func_00984220(s->u600, p);
}
