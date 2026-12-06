#include "common.h"
extern "C" {
extern void* D_00873234;
extern s8 D_008742FC;
extern u8 D_009999D0[];
extern u8 D_00999CF0[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* o, void* d, void* m);
s32 func_002AF780(void* m, s32 id, void* p, s32 a, s32 b);
s32 func_002AF860(void* m, s32 h);
f32 fabsf(f32);
}
static inline void* Mgr() {
    if (!D_00873234) {
        if (!D_008742FC) {
            func_002AF3C0(D_009999D0);
            func_00539F80(D_009999D0, (void*)func_002AF400, D_00999CF0);
            D_008742FC = 1;
        }
        D_00873234 = D_009999D0;
    }
    return D_00873234;
}
struct Cnt {
    long use_count_;
    long weak_count_;
    virtual ~Cnt();
    virtual void dispose();
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            if (--weak_count_ == 0) destroy();
        }
    }
};
struct SC {
    Cnt* pi_;
    ~SC() { if (pi_ != 0) pi_->release(); }
};
struct SP {
    void* px;
    SC pn;
};
struct CO_0098D2F0_0098F3A0 {
    s32 w[3];
    CO_0098D2F0_0098F3A0(const void* name);
    ~CO_0098D2F0_0098F3A0();
};
extern "C" u8 D_009991F0[];
extern "C" SP func_001620C0(void* p, const CO_0098D2F0_0098F3A0& o, f32 f);
struct M { u8 b[0x40]; };
struct Q {
    u8 p0[0xE8]; s32 wE8; u8 pEC[0x4D0 - 0xEC]; M m4D0; u8 p510[0x5A0 - 0x510]; u8 u5A0[4];
    u8 p5A4[0x620 - 0x5A4];
    f32 f620; f32 f624; f32 f628; u8 p62C[0x640 - 0x62C]; s32 w640; s32 w644[20];
    u8 p694[0x7E0 - 0x694]; f32 f7E0; f32 f7E4; u8 p7E8[0x7F0 - 0x7E8]; s32 w7F0; s32 w7F4;
    void set(const f32& a, f32 b) { f624 = a; f628 = b; }
};
struct S { u8 p0[0x5C]; Q* q; };
extern "C" void func_00994F90(Q* q, s32 n);
extern "C" void func_009955C0(Q* q);
extern "C" void func_000DBC90(s32 a, s32 b, M* c, M* d);
extern "C" void BossEggBeetleMissile_CStateReady_vfunc05_BEETLE(S* s) {
    Q* q = s->q;
    q->f624 += q->f628;
    if (q->f624 >= 0.03f && q->f628 > 0.0f) {
        q->set(0.03f, -0.003f);
    } else if (q->f624 <= -0.03f && q->f628 < 0.0f) {
        q->set(-0.03f, 0.003f);
    }
    q->f7E4 += q->f624;
    Q* q2 = s->q;
    f32 a = q2->f7E0;
    if (fabsf(a) != 0.0f) {
        f32& rr = q2->f7E0;
        if (a < 0.0f) {
            f32 t = a; t += 0.1f; rr = t;
            f32& r2 = s->q->f7E0;
            if (r2 > 0.0f) r2 = 0.0f;
        } else {
            rr = a - 0.1f;
            f32& r2 = s->q->f7E0;
            if (r2 < 0.0f) r2 = 0.0f;
        }
    } else {
        q2->w7F0++;
        if (s->q->w7F0 == 30) {
            func_00994F90(s->q, 0);
        } else if (s->q->w7F0 > 60) {
            func_001620C0(s->q->u5A0, CO_0098D2F0_0098F3A0(D_009991F0), 0.0f);
        }
    }
    func_009955C0(s->q);
    Q* r = s->q;
    s32 done = 0;
    for (s32 i = 0; i < 20; i++) {
        s32* e = &r->w644[i];
        if (*e == -1) {
            if (!done) {
                M t;
                func_000DBC90(r->wE8, r->w640, &t, &r->m4D0);
                *e = func_002AF780(Mgr(), 0x66, &t, 0, 1);
                done = 1;
            }
        } else {
            if (!func_002AF860(Mgr(), *e)) *e = -1;
        }
    }
}
