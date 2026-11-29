#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
struct Q {
    u8 p0[0x420]; s32 u420; s32 u424; s32 u428; s32 u42C; f32 f430; f32 f434;
    s32 u438; s32 u43C; u8 p2[0x47C - 0x440]; s32 u47C;
};
struct E {
    u8 p0[0x5C]; Q* u5C; u8 p1[0x2EC - 0x60]; s32 u2EC; u8 p2[0x3C4 - 0x2F0]; s32 u3C4;
    u8 p3[4]; f32 f3CC; u8 p4[4]; f32 f3D4; s32 u3D8; f32 f3DC; f32 f3E0; u8 p5[0x3F0 - 0x3E4];
    V v3F0; s32 u400;
};
struct K { V v; u8 p0[0x18 - 0x10]; f32 f18; u8 p1[0x20 - 0x1C]; };
struct T { K** u0; };
struct P { f32 f0; f32 f4; u8 p0[4]; f32 fC; f32 f10; f32 f14; u8 p1[0x28 - 0x18]; u32 u28; };
struct S { u8 p0[0xC]; E** uC; u32 u10; u8 p1[0x34 - 0x14]; s32 u34; s32 u38; u8 p2[4]; u32 u40; f32 f44; };
extern "C" {
extern void* D_00873234;
extern s8 D_00872CEC;
extern u8 D_0087C600[];
extern u8 D_00898170[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002AFBD0(void*, s32);
void func_0023AF90(Q*, s32, s32);
V func_000DB420(V*, const V&);
}
static inline void* GetMgr() {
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
static inline void Set(Q* q, f32 a, f32 b, s32 c) {
    if (q) {
        q->u424 = 0;
        q->u428 = 1;
        q->u42C = 0;
        q->f430 = a;
        q->f434 = b;
        q->u47C = c;
    }
}
static inline void Play(E* q, K* k, f32 b, s32 d, f32 c) {
    f32 a = k->f18 * q->f3D4;
    if (q->u3C4) {
        q->f3CC = a;
        q->u3D8 = 0;
        q->f3DC = b;
        q->f3E0 = c;
        func_000DB420(&q->v3F0, k->v);
        q->u400 = d;
        q->u2EC = 1;
    }
}
static inline s32 Busy(S* s) {
    for (u32 i = 0; i < s->u10; i++) {
        s32 b = ~s->uC[i]->u2EC != 0;
        if (b) return 1;
    }
    return 0;
}
extern "C" void func_0048DDD0(S* s, T* t, P* f) {
    u32 i;
    switch (s->u38) {
    case 0:
        for (i = 0; i < s->u10; i++) Set(s->uC[i]->u5C, f->f0, -1.0f, 1);
        s->u38++;
        break;
    case 1: {
        if (s->f44 < f->f0) return;
        K* k = t->u0[s->u40];
        for (i = 0; i < s->u10; i++, k++) {
            Play(s->uC[i], k, f->fC, !(f->f4 >= 0.0f), (f->u28 >> i & 1) ? f->f14 : f->f10);
        }
        s->u38++;
        break;
    }
    default:
        if (!Busy(s)) {
            for (i = 0; i < s->u10; i++) {
                Q* q = s->uC[i]->u5C;
                if (q) {
                    q->u424 = 2;
                    func_0023AF90(q, q->u420, 0);
                    if (q->u438 >= 0) {
                        func_002AFBD0(GetMgr(), q->u438);
                        q->u438 = -1;
                    }
                    if (q->u43C >= 0) {
                        func_002AFBD0(GetMgr(), q->u43C);
                        q->u43C = -1;
                    }
                }
            }
            s->u34 = -1;
        }
        break;
    }
}
