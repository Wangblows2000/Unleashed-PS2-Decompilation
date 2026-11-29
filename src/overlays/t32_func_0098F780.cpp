#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class C_0086BA78 {
public:
    f32 x, y, z;
    C_0086BA78(const C_0086BA78& o) { func_001F9760(this, &o); }
    virtual ~C_0086BA78() {}
};
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
struct G {
    s32 a; s32 b; u8 c;
    void Play(const class C_0086BA78& pos);
};
struct O { u8 p0[0x1104]; s32 u1104; };
extern "C" C_0086BA78 D_007C2DD0;
extern G D_0099ECC0[];
extern G D_0099ECCC[];
extern G D_0099ED20[];
extern G D_0099ED2C[];
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
inline void G::Play(const C_0086BA78& pos) {
    G* g = this;
    if (g != 0) {
        if (g->c) func_002C5D30(g->a, &pos, 500.0f, 0, 0);
        else func_002C5C30(g->b, 0, 0, 0);
    }
}
extern "C" void func_0098F780(O* s, f32 t) {
    switch (s->u1104) {
    case 0:
        if (t >= 0.0f) {
            D_0099ECC0->Play(C_0086BA78(D_007C2DD0));
            D_0099ECCC->Play(C_0086BA78(D_007C2DD0));
            s->u1104++;
        }
        break;
    case 1:
        if (t >= 21.0f) {
            D_0099ED20->Play(C_0086BA78(D_007C2DD0));
            s->u1104++;
        }
        break;
    case 2:
        if (t >= 26.0f) {
            D_0099ECC0->Play(C_0086BA78(D_007C2DD0));
            s->u1104++;
        }
        break;
    case 3:
        if (t >= 71.0f) {
            D_0099ED2C->Play(C_0086BA78(D_007C2DD0));
            s->u1104++;
        }
        break;
    }
}
