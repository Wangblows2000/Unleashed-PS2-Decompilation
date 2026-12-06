#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
struct F3 { f32 x, y, z; };
struct E { F3 p; u8 pad[0x30 - 0xC]; };
struct A { u8 p0[0x28]; s32 u28; };
struct H { u8 p0[4]; s16 h4; s16 h6; };
struct S {
    u8 p0[4]; A* u4; u8 p1[0x20 - 8]; u8 b20; u8 p2[3]; s32 u24; u8 p3[0x40 - 0x28];
    V v40; V v50; u8 p4[0x80 - 0x60]; F3 v80; u8 p5[0xC0 - 0x8C]; F3 vC0; u8 p6[0xF0 - 0xCC];
    E* uF0; void* uF4; void* uF8; u8 p7[0x108 - 0xFC]; void* u108; u8 p8[4]; f32 f110; u8 p9[4];
    void* u118; u8 pA[0x124 - 0x11C]; u32 u124; s32 u128; s32 u12C; f32 f130; f32 f134; u32 u138;
};
extern "C" {
extern V D_007C2DD0;
void func_0039BAD0(void*, A*, void*, f32);
void func_0051DA10(void*, void*, void*, s32, f32);
H* func_0039CD70(S*, void*);
s32 func_0039CC60(S*);
void CNNExtractMotion_vfunc03(void*, s32);
V func_000DB420(V*, const V&);
}
extern "C" void func_0039C150(S* s, f32 dt) {
    s32 done = 0;
    if (!s->u4) return;
    if (!s->u108) return;
    if (s->u12C) {
        s->f134 += s->f130;
        if (s->f134 >= 1.0f) {
            s->f134 = 1.0f;
            s->u12C = 0;
        }
        func_0039BAD0(s->uF8, s->u4, s->u118, s->f110);
        func_0051DA10(s->uF0, s->uF4, s->uF8, s->u4->u28, s->f134);
        s->v80.x = 0.0f;
        s->v80.y = 0.0f;
        s->v80.z = 0.0f;
        done = 1;
    } else {
        f32 lo = (f32)func_0039CD70(s, s->u108)->h4;
        f32 hi = (f32)(func_0039CD70(s, s->u108)->h6 - 1);
        if (!func_0039CC60(s)) {
            if (s->u124 & 2) {
                s->f110 -= dt;
                if (s->f110 < lo) {
                    if (s->u124 & 1) {
                        s->f110 = hi;
                        s->u128++;
                        CNNExtractMotion_vfunc03(&s->b20, 0);
                    } else {
                        s->f110 = lo;
                        s->u128 = 1;
                        s->u124 = 8;
                    }
                }
            } else {
                s->f110 += dt;
                if (s->f110 > hi) {
                    if (s->u124 & 1) {
                        s->f110 = lo;
                        done = 1;
                        s->u128++;
                        s->v80.x = 0.0f;
                        s->v80.y = 0.0f;
                        s->v80.z = 0.0f;
                    } else {
                        s->f110 = hi;
                        s->u128 = 1;
                        s->u124 = 8;
                    }
                }
            }
        }
        func_0039BAD0(s->uF0, s->u4, s->u118, s->f110);
    }
    if (s->b20) {
        E* p = &s->uF0[s->u24];
        s->vC0.x = p->p.x;
        s->vC0.y = p->p.y;
        s->vC0.z = p->p.z;
        if (s->u138 & 1) {
            s->v40.x = p->p.x - s->v80.x;
            s->v50.x = 60.0f * s->v40.x / dt;
            p->p.x = 0.0f;
        }
        if (s->u138 & 2) {
            s->v40.y = p->p.y - s->v80.y;
            s->v50.y = 60.0f * s->v40.y / dt;
            p->p.y = 0.0f;
        }
        if (s->u138 & 4) {
            s->v40.z = p->p.z - s->v80.z;
            s->v50.z = 60.0f * s->v40.z / dt;
            p->p.z = 0.0f;
        }
        s->v80.x = s->vC0.x;
        s->v80.y = s->vC0.y;
        s->v80.z = s->vC0.z;
        if (done) {
            func_000DB420(&s->v40, D_007C2DD0);
            func_000DB420(&s->v50, D_007C2DD0);
        }
    }
}
