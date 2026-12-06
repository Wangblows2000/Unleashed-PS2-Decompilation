#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class CVector_PHOENIX {
public:
    f32 x, y, z;
    CVector_PHOENIX(const CVector_PHOENIX& o) { func_001F9760(this, &o); }
    CVector_PHOENIX(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_PHOENIX() {}
};
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002C2510(void* obj);
extern "C" void func_002C2570(void* obj, s32 flags);
extern "C" void func_002C5000(void* p, s32 a, s32 id, s32 b);
struct SndMgr { u8 u0; u8 pad[3]; void* u4; };
extern SndMgr* D_00873264;
extern s8 D_008742D8;
extern u8 D_0099FEA0[];
extern u8 D_009A00D0[];
static inline SndMgr* Mgr3() {
    if (!D_00873264) {
        if (!D_008742D8) {
            func_002C2510(D_0099FEA0);
            __register_global_object(D_0099FEA0, (void*)func_002C2570, D_009A00D0);
            D_008742D8 = 1;
        }
        D_00873264 = (SndMgr*)D_0099FEA0;
    }
    return D_00873264;
}
static inline void StopSnd(s32 a, s32 id) {
    SndMgr* m = Mgr3();
    if (m && m->u0 && m->u4) func_002C5000(m->u4, a, id, -1);
}
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
struct G {
    s32 a; s32 b; u8 c;
    s32 Play(const CVector_PHOENIX& pos);
    void Stop(s32 id);
};
inline s32 G::Play(const CVector_PHOENIX& pos) {
    G* g = this;
    if (g != 0) {
        if (g->c) return func_002C5D30(g->a, &pos, 500.0f, 0, 0);
        else return func_002C5C30(g->b, 0, 0, 0);
    }
    return -1;
}
inline void G::Stop(s32 id) {
    G* g = this;
    if (g && id >= 0) {
        if (g->c) StopSnd(id, g->a);
        else StopSnd(id, g->b);
    }
}
struct Q { u8 b[0x40]; };
struct B16 { u8 b[16]; B16() {} };
struct CC_0099BF30 {
    u8 p0[0x10];
    CVector_PHOENIX v0, v1, v2, v3;
    u8 p50[8];
    void* u58; f32 u5C; s32 u60; s32 u64;
    CC_0099BF30();
};
struct CC_0099B1B0 {
    u8 b[0xF40];
    CC_0099B1B0(const CC_0099BF30& p);
    void* operator new(unsigned int n);
};
extern "C" void* func_000D6BD0(unsigned int);
inline void* CC_0099B1B0::operator new(unsigned int n) { return func_000D6BD0(n); }
struct Cnt { s32 v; };
struct P594 { u8 p[0x110]; f32 f110; u8 p1[0x128 - 0x114]; u32 u128; };
struct O {
    u8 p0[0x520]; CVector_PHOENIX u520; u8 p1[0x594 - 0x530]; P594* u594;
    u8 p2[0xA84 - 0x598]; f32 fA84; u8 p3[0xB50 - 0xA88]; CVector_PHOENIX vB50;
    u8 p4[0xBB8 - 0xB60]; f32 fBB8; u8 p5[0xBC0 - 0xBBC]; s32 uBC0;
    u8 p6[0xBD0 - 0xBC4]; Cnt cBD0; u8 p7[0x10EC - 0xBD4]; s32 u10EC;
    u8 p8[0x1104 - 0x10F0]; s32 u1104;
};
extern G D_0099EB10[];
extern G D_0099EB7C[];
extern "C" CVector_PHOENIX D_007C2DD0;
extern void* D_00872FCC;
extern "C" s32 func_00680488();
extern "C" void* func_001FE690(const B16&);
extern "C" void* Bitset128_ConstructWithBit(const B16&, s32);
extern "C" void* func_001FEF90(void*, void*, void*);
extern "C" Cnt func_002F3800(Cnt*, s32);
extern "C" s32 func_002F37E0(Cnt*);
extern "C" void func_009875B0(O*, s32, Q*);
extern "C" CVector_PHOENIX func_001F9D00(const Q&);
extern "C" CVector_PHOENIX func_00984190(CVector_PHOENIX& a, const CVector_PHOENIX& b);
extern "C" CVector_PHOENIX func_00984D00(const CVector_PHOENIX& a, const CVector_PHOENIX& b);
extern "C" CVector_PHOENIX func_00984D10(const CVector_PHOENIX& a, const CVector_PHOENIX& b);
extern "C" void Vec3_Normalize(CVector_PHOENIX*);
extern "C" void func_001F94D0(CVector_PHOENIX*, f32);
extern "C" void func_0098C150(O* s) {
    Q m;
    f32 t = s->u594->f110;
    if (t >= 12.0f && t < 28.0f) {
        if (t >= 12.0f && s->u1104 == 0) {
            D_0099EB10->Play(s->u520);
            s->u10EC = D_0099EB7C->Play(s->u520);
            s->u1104++;
        }
        CC_0099BF30 x;
        s32 tab[4] = { 15, 16, 17, 18 };
        CVector_PHOENIX v(D_007C2DD0);
        s->fA84 += 1.0f;
        if (s->fA84 > 2.0f) {
            CVector_PHOENIX c(s->vB50);
            x.u58 = func_001FEF90(D_00872FCC, func_001FE690(B16()), Bitset128_ConstructWithBit(B16(), 0x1B));
            c.y += 0.5f;
            x.u5C = 100.0f;
            x.u64 = 4;
            for (u32 i = 0; i < 6; i++) {
                CVector_PHOENIX d((f32)(func_00680488() % 4 - 2), (f32)(func_00680488() % 4 - 2), (f32)(func_00680488() % 4 - 2));
                func_002F3800(&s->cBD0, 0);
                func_009875B0(s, tab[i & 3], &m);
                func_00984190(x.v0, func_001F9D00(m));
                func_00984190(x.v3, x.v0);
                func_00984190(x.v1, func_00984D10(func_00984D00(c, d), x.v0));
                Vec3_Normalize(&x.v1);
                func_001F94D0(&x.v1, 20.0f);
                x.u60 = func_002F37E0(&s->cBD0);
                new CC_0099B1B0(x);
            }
            s->fA84 = 0.0f;
            return;
        }
    } else if (t >= 28.0f) {
        if (s->u1104 == 1) {
            D_0099EB7C->Stop(s->u10EC);
            s->u1104 = 0;
        }
    }
    if ((f32)s->u594->u128 >= s->fBB8) s->uBC0 = 1;
}
