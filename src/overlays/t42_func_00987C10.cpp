#include "common.h"
struct CO_00990B00_00991A50 {
    char pad[12];
    CO_00990B00_00991A50(const char* n);
};
struct Cnt {
    long use; long weak;
    virtual void v0(); virtual void dispose(); virtual void destroy();
};
struct SP {
    void* px; Cnt* pn;
    ~SP() {
        Cnt* p = pn;
        if (p) {
            if (--p->use == 0) {
                p->dispose();
                if (--p->weak == 0) p->destroy();
            }
        }
    }
};
struct H { u8 p0[4]; u16 f4; };
struct S {
    u8 p0[0xCC]; s32 uCC; u8 pD0[0xA10 - 0xD0]; s32 uA10; u8 pA14[0xA60 - 0xA14]; s32 uA60;
    u8 pA64[0xA78 - 0xA64]; s32 uA78; s32 uA7C; u8 pA80[8]; u8 uA88[0xCF0 - 0xA88]; s32 uCF0;
    u8 pCF4[0xD04 - 0xCF4]; H* uD04; u8 pD08[0xDB8 - 0xD08]; s32 uDB8; s32 uDBC;
    u8 pDC0[0x106C - 0xDC0]; s32 u106C; s32 u1070; u8 p1074[0x10A0 - 0x1074]; s32 w10A0[6];
    s32 u10B8; s32 u10BC; s32 u10C0;
};
extern "C" char D_009A3A78[];
extern "C" void func_00991A50(void*, s32);
extern "C" SP func_001620C0(void*, CO_00990B00_00991A50*, f32);
extern "C" void func_002AFC50(void*, s32);
extern "C" void func_009855C0(S*);
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" s32 func_0098D780(void*, s32, s32, s32);
extern "C" void* D_00873234;
extern "C" s8 D_00874350;
extern "C" u8 D_009A6450[];
extern "C" u8 D_009A6440[];
static inline void* inst() {
    if (D_00873234 == 0) {
        if (D_00874350 == 0) {
            func_002AF3C0(D_009A6450);
            func_00539F80(D_009A6450, (void*)func_002AF400, D_009A6440);
            D_00874350 = 1;
        }
        D_00873234 = D_009A6450;
    }
    return D_00873234;
}
extern "C" void func_00987C10(S* s) {
    s->uCC = 0;
    s->uA60 = 0;
    s->uA78 = 0;
    s->uA7C = 0;
    s->uDB8 = 0;
    s->uDBC = 0;
    s->uA10 = 1;
    s->uCF0 = 5;
    func_002AFC50(inst(), s->u106C);
    func_002AFC50(inst(), s->u1070);
    func_0098D780(s, 0x41FAE, 1, s->u10B8);
    s->u10B8 = -1;
    func_0098D780(s, 0xC1FAE, 1, s->u10C0);
    s->u10C0 = -1;
    if (s->uD04) {
        s->uD04->f4 |= 1;
        s->uD04 = 0;
        func_0098D780(s, 0x51FAE, 1, s->u10BC);
        s->u10BC = -1;
    }
    for (u32 i = 0; i < 6; i++) {
        func_002AFC50(inst(), s->w10A0[i]);
    }
    func_009855C0(s);
    func_0098D780(s, 0x151FAE, 0, -1);
    CO_00990B00_00991A50 a(D_009A3A78);
    func_001620C0(s->uA88, &a, 0.0f);
    func_00991A50(&a, -1);
}
