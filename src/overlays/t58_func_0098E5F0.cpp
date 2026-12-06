#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class CVector_PHOENIX {
public:
    f32 x, y, z;
    CVector_PHOENIX(const CVector_PHOENIX& o) { func_001F9760(this, &o); }
    virtual ~CVector_PHOENIX() {}
};
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
struct G {
    s32 a; s32 b; u8 c;
    void Play(const CVector_PHOENIX& pos);
};
inline void G::Play(const CVector_PHOENIX& pos) {
    G* g = this;
    if (g != 0) {
        if (g->c) func_002C5D30(g->a, &pos, 500.0f, 0, 0);
        else func_002C5C30(g->b, 0, 0, 0);
    }
}
struct Q { u8 b[0x40]; };
struct O {
    u8 p00[0x520]; CVector_PHOENIX u520; u8 p0[0xA48 - 0x530]; f32 uA48; u8 p1[0xC10 - 0xA4C]; s32 uC10; u8 p2[0x1104 - 0xC14]; s32 u1104;
};
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32, void*, s32, s32);
extern void* D_00873234;
extern s8 D_008742D4;
extern u8 D_0099FE70[];
extern u8 D_009A0140[];
static inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_008742D4) {
            func_002AF3C0(D_0099FE70);
            __register_global_object(D_0099FE70, (void*)func_002AF400, D_009A0140);
            D_008742D4 = 1;
        }
        D_00873234 = D_0099FE70;
    }
    return D_00873234;
}
extern "C" Q D_007C2DE0;
extern "C" CVector_PHOENIX D_007C2DD0;
extern G D_0099ED08[];
extern G D_0099EC90[];
extern G D_0099ECFC[];
extern G D_0099EC18[];
extern G D_0099EBDC[];
extern G D_0099ECA8[];
extern void* D_00872F48;
extern "C" void func_001FA490(Q*, const Q*);
extern "C" void func_001FA090(Q*, f32, f32, f32);
extern "C" void func_009875B0(O*, s32, Q*);
extern "C" CVector_PHOENIX func_001F9D00(const Q&);
extern "C" void* func_001ED970(void*);
extern "C" void func_003CA780(void*, f32);
extern "C" void func_0098E5F0(O* s, f32 t) {
    Q m;
    func_001FA490(&m, &D_007C2DE0);
    switch (s->u1104) {
    case 0:
        if (t >= 16.0f) {
            D_0099ED08->Play(CVector_PHOENIX(D_007C2DD0));
            s->u1104++;
        }
        break;
    case 1:
        if (t >= 18.0f) {
            D_0099EC90->Play(CVector_PHOENIX(D_007C2DD0));
            s->u1104++;
        }
        break;
    case 2:
        if (t >= 40.0f) {
            D_0099ECFC->Play(CVector_PHOENIX(D_007C2DD0));
            f32 v = s->uA48 - 5.0f;
            if (v <= 140.0f) s->uC10 = 1;
            if (v <= 80.0f) s->uC10 = 2;
            s->uA48 = v;
            func_003CA780(func_001ED970(D_00872F48), s->uA48 / 200.0f);
            func_009875B0(s, 0xD, &m);
            func_001FA090(&m, 2.0f, 2.0f, 2.0f);
            func_002AF780(GetMgr(), 3, &m, 0, 1);
            CVector_PHOENIX pos = func_001F9D00(m);
            D_0099EC18->Play(pos);
            D_0099EBDC->Play(pos);
            s->u1104++;
        }
        break;
    case 3:
        if (t >= 43.0f) {
            D_0099ECA8->Play(CVector_PHOENIX(D_007C2DD0));
            s->u1104++;
        }
        break;
    case 4:
        if (t >= 82.0f) {
            D_0099ECA8->Play(CVector_PHOENIX(D_007C2DD0));
            s->u1104++;
        }
        break;
    case 5:
        if (t >= 110.0f) {
            f32 v = s->uA48 - 5.0f;
            if (v <= 140.0f) s->uC10 = 1;
            if (v <= 80.0f) s->uC10 = 2;
            s->uA48 = v;
            func_003CA780(func_001ED970(D_00872F48), s->uA48 / 200.0f);
            func_009875B0(s, 0xD, &m);
            func_001FA090(&m, 2.0f, 2.0f, 2.0f);
            func_002AF780(GetMgr(), 3, &m, 0, 1);
            CVector_PHOENIX pos = func_001F9D00(m);
            D_0099EC18->Play(pos);
            D_0099EBDC->Play(pos);
            s->u1104++;
        }
        break;
    }
}
