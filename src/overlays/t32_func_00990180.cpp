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
struct P { u8 p0[0x110]; f32 f110; u8 p1[0x128 - 0x114]; u32 u128; };
struct O {
    u8 p0[0x520]; CVector_PHOENIX u520; u8 p1[0x594 - 0x530]; P* u594; u8 p2[0xCF0 - 0x598]; s32 uCF0; s32 pCF4; s32 uCF8;
    u8 p3[0x1104 - 0xCFC]; s32 u1104; u32 u1108;
};
extern "C" CVector_PHOENIX D_007C2DD0;
extern G D_0099EB10[];
extern G D_0099ED44[];
extern G D_0099EC6C[];
extern G D_0099EBE8[];
extern "C" s32 func_0039CC40(P*);
extern "C" void func_0098E5F0(O*);
extern "C" void func_0098ED50(O*);
extern "C" void func_0098F1D0(O*);
extern "C" void func_0098F780(O*, f32);
extern "C" void func_0098FAC0(O*);
extern "C" void func_009875B0(O*, s32, Q*);
extern "C" CVector_PHOENIX func_001F9D00(const Q&);
extern "C" void func_00990180(O* s) {
    s32 st = func_0039CC40(s->u594);
    P* p = s->u594;
    f32 t = p->f110;
    if (s->uCF0 || s->uCF8) {
        switch (st) {
        case 0x1B: {
            u32 n = p->u128;
            if (t >= 12.0f && s->u1104 == 0) {
                D_0099EB10->Play(s->u520);
                s->u1104++;
            } else if (s->u1108 < n) {
                s->u1104 = 0;
            }
            break;
        }
        case 0:
            func_0098E5F0(s);
            break;
        case 1:
            func_0098ED50(s);
            break;
        case 2:
            func_0098F1D0(s);
            break;
        case 3:
            func_0098F780(s, t);
            break;
        case 4:
            func_0098FAC0(s);
            break;
        case 5:
            if (t >= 20.0f && s->u1104 == 0) {
                D_0099ED44->Play(CVector_PHOENIX(D_007C2DD0));
                s->u1104++;
            }
            break;
        case 9:
            if (t >= 100.0f && s->u1104 == 0) {
                Q bone;
                func_009875B0(s, 0x13, &bone);
                CVector_PHOENIX pos = func_001F9D00(bone);
                D_0099EC6C->Play(pos);
                s->u1104++;
            }
            break;
        case 10:
            if (t >= 120.0f && s->u1104 == 0) {
                Q bone;
                func_009875B0(s, 0x13, &bone);
                CVector_PHOENIX pos = func_001F9D00(bone);
                D_0099EBE8->Play(pos);
                s->u1104++;
            }
            break;
        }
    }
}
