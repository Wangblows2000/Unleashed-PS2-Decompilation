#include "common.h"
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    CVector_KEEPER(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~CVector_KEEPER() {}
};
struct Q4 { f32 x; f32 y; f32 z; f32 w; };
struct M { u8 b[0x40]; };
struct O {
    u8 p0[0x20]; u8 u20[0x500]; CVector_KEEPER v520; Q4 q530;
    u8 p1[0x9BC - 0x540]; s32 u9BC; M m9C0; Q4 qA00;
    u8 p2[0xD50 - 0xA10]; u8 uD50[0x10];
    u8 p3[0x11F4 - 0xD60]; s32 u11F4; u8 p4[0x1238 - 0x11F8]; s32 u1238; s32 u123C;
    u8 p5[0x1294 - 0x1240]; s32 u1294;
};
extern "C" const CVector_KEEPER D_007C2DD0;
extern "C" void* D_008733FC;
extern "C" CVector_KEEPER func_00984890(void*, const CVector_KEEPER&);
extern "C" void func_001FA0A0(M*);
extern "C" void func_001F9E80(M*, const Q4&);
extern "C" void func_001F9D70(M*, const CVector_KEEPER&);
extern "C" Q4 func_001F8AC0(const CVector_KEEPER&, s32);
extern "C" void func_00389E90(s32, M*);
extern "C" void func_0038A000(s32, M*);
extern "C" s32 func_0010BB70(void*);
extern "C" void func_0038AF20(void*, s32, s32);
static inline void reset(O* s) { func_00984890(s->uD50, D_007C2DD0); }
extern "C" void func_009986F0(O* s) {
    if (s->u123C == 0) {
        reset(s);
        func_001FA0A0(&s->m9C0);
        func_001F9E80(&s->m9C0, s->q530);
        if (s->u1238 == 0) {
            func_001F9D70(&s->m9C0, CVector_KEEPER(0.0f, 0.03f, 0.0f));
            s->qA00 = func_001F8AC0(CVector_KEEPER(0.0f, 1.0f, 0.0f), 0x3FFF);
            func_001F9E80(&s->m9C0, s->qA00);
            func_00389E90(0, &s->m9C0);
        } else {
            func_001F9D70(&s->m9C0, s->v520);
            s->qA00 = func_001F8AC0(CVector_KEEPER(0.0f, 1.0f, 0.0f), 0x3FFF);
            func_001F9E80(&s->m9C0, s->qA00);
            func_0038A000(10, &s->m9C0);
        }
        void* d = D_008733FC;
        func_0038AF20(d, 0, func_0010BB70(s->u20));
        s->u123C = 1;
        s->u11F4 = 0;
        s->u9BC = 0;
        s->u1294 = 0;
    }
}
