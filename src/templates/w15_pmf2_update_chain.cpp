// Family template: per-frame update of an object with a two-state machine: (this->*tbl[u8 at +0x254])(dt)
// through a local table of two PMFs copied from .rodata ({0, -1, func}; the targets are themselves state
// dispatchers, families w10_pmf2_distinct_dispatch / w15_pmf4_dispatch_u8), then a fixed sequence of updates
// on members (+0x224 with 2.0f, +0x260, +0x1B4 with the word at +0x2A0 and +0xC0, two lookups through
// func_00109540 / func_001090D0 applied to +0x260) and func_0045EA30(this, dt). Four instances of one class
// template (same callees, own tables). Member targets from each instance's .rodata (table below). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15PU_TABLE
#define DEF_W15PU_TABLE
#define W15PU_CAT2(a, b) a##b
#define W15PU_CAT(a, b) W15PU_CAT2(a, b)
#define W15PU_T0_0045F450 func_0045F880
#define W15PU_T1_0045F450 func_0045F6E0
#define W15PU_T0_0045FBC0 func_00460030
#define W15PU_T1_0045FBC0 func_0045FE50
#define W15PU_T0_00460390 func_00460830
#define W15PU_T1_00460390 func_00460620
#define W15PU_T0_00460B80 func_00460FF0
#define W15PU_T1_00460B80 func_00460E30
extern "C" {
void func_003D80C0(void* p, f32 v);
void func_001FA0A0(void* p);
void func_003D7DB0(void* a, s32 b, void* c, void* d);
void* func_00109540(void* self, s32 i);
void func_001FE260(void* o, void* p);
void* func_001090D0(void* self, s32 i);
void func_002152F0(void* o, void* p);
}
#endif
struct W15PuObj {
    u8 pad0[0xC0]; u8 mC0[0x1B4 - 0xC0]; u8 m1B4[0x224 - 0x1B4]; u8 m224[0x254 - 0x224]; u8 state; u8 pad255[0xB];
    u8 m260[0x2A0 - 0x260]; s32 w2A0;
    void W15PU_CAT(W15PU_T0_, @SELF@)(f32 dt);
    void W15PU_CAT(W15PU_T1_, @SELF@)(f32 dt);
};
extern "C" void func_0045EA30(W15PuObj* self, f32 dt);
extern "C" void func_@SELF@(W15PuObj* self, f32 dt) {
    void (W15PuObj::*tbl[2])(f32) = { &W15PuObj::W15PU_CAT(W15PU_T0_, @SELF@), &W15PuObj::W15PU_CAT(W15PU_T1_, @SELF@) };
    (self->*tbl[self->state])(dt);
    func_003D80C0(self->m224, 2.0f);
    func_001FA0A0(self->m260);
    func_003D7DB0(self->m1B4, self->w2A0, self->m260, self->mC0);
    func_001FE260(func_00109540(self, 0), self->m260);
    func_002152F0(func_001090D0(self, 0), self->m260);
    func_0045EA30(self, dt);
}
