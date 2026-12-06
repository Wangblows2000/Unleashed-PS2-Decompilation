#include "common.h"
class CVector_PHOENIX {
public:
    f32 x, y, z;
    virtual ~CVector_PHOENIX() {}
};
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
struct G {
    s32 a; s32 b; u8 c;
    s32 Play(const CVector_PHOENIX& pos);
};
inline s32 G::Play(const CVector_PHOENIX& pos) {
    G* g = this;
    s32 r;
    if (g != 0) {
        if (g->c) r = func_002C5D30(g->a, &pos, 500.0f, 0, 0);
        else r = func_002C5C30(g->b, 0, 0, 0);
    } else {
        r = -1;
    }
    return r;
}
struct V4 {
    f32 x, y, z, w;
    V4& operator=(const V4& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
};
struct Q { u8 b[0x40]; };
struct F8 { s32 a, b; F8(s32 x, s32 y) { b = y; a = x; } };
struct P2 { u8 p0[0x110]; V4 v110; };
struct O {
    u8 p0[0x4D0]; Q u4D0; u8 p1[0x520 - 0x510]; CVector_PHOENIX u520; u8 p2[0xA28 - 0x530]; void* uA28; s32 uA2C;
    u8 p3[0xA48 - 0xA30]; f32 uA48; u8 p4[0xB78 - 0xA4C]; s32 uB78; u8 p5[4]; V4 uB80; V4 uB90; V4 uBA0;
    u8 p6[0xC28 - 0xBB0]; f32 uC28, uC2C, uC30, uC34, uC38; s32 uC3C; f32 uC40, uC44;
    u8 p7[0xF14 - 0xC48]; s32* uF14; u8 p8[4]; void* uF1C; u8 p9[0x10F0 - 0xF20]; s32 u10F0;
};
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32, void*, s32, s32);
extern "C" s32 func_002AF860(void* mgr, s32);
extern void* D_00873234;
extern s8 D_008742D4;
extern u8 D_0099FE70[];
extern u8 D_009A0140[];
extern "C" s32 D_0099EAC0[];
extern G D_0099EB34[];
extern void* D_008730C4;
extern P2* D_00872F48;
extern "C" s32 D_0087F7D4[];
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
extern "C" void func_001F7BD0(O*, s32, s32);
extern "C" void func_00990510(O*);
extern "C" void* func_000D6BE0(u32);
extern "C" void* func_00539830(void*, void*, void*, int, int);
extern "C" void func_00990B90(void*);
extern "C" void func_009875B0(O*, s32, Q*);
extern "C" void func_009876E0(O*, s32);
extern "C" CVector_PHOENIX func_001F9D00(const Q&);
extern "C" void func_009867E0(O*);
extern "C" void func_00986DC0(O*);
extern "C" void func_00995560(O*);
extern "C" void func_0024B590(void*, f32*);
extern "C" void func_0024B5A0(void*, f32);
extern "C" void* func_001ED970(void*);
extern "C" void func_003CA780(void*, f32);
extern "C" s32 func_00298870(void*, s32);
extern "C" void func_00298E00(void*, s32, F8);
extern "C" void func_00298C50(void*, s32, s32);
extern "C" void func_00279210(O*, s32);
static inline void mk(O* s, u32 i) {
    if (!func_002AF860(GetMgr(), s->uF14[i])) {
        Q m;
        func_009875B0(s, D_0099EAC0[i], &m);
        s->uF14[i] = func_002AF780(GetMgr(), 0x84, &m, 0, 0);
    }
}
extern "C" void func_009920B0(O* s) {
    func_001F7BD0(s, 2, 0x010003E8);
    func_00990510(s);
    s->uF14 = 0;
    s->uF14 = (s32*)func_000D6BE0(0x4C);
    for (u32 i = 0; i < 19; i++) s->uF14[i] = -1;
    for (u32 i = 0; i < 19; i++) mk(s, i);
    s->uF1C = 0;
    s->uF1C = func_00539830(func_000D6BE0(0x78), (void*)func_00990B90, 0, 8, 0xD);
    func_009876E0(s, 0);
    func_001F9D00(s->u4D0);
    func_009867E0(s);
    func_00986DC0(s);
    func_00995560(s);
    s->uC28 = 800.0f;
    s->uC2C = 1.0f;
    s->uC30 = 100.5f;
    s->uC34 = 0.5f;
    s->uC38 = 0.0f;
    s->uC40 = 0.0f;
    s->uC44 = 0.5f;
    s->uC3C = 0x5555;
    func_0024B590(D_008730C4, &s->uC28);
    func_0024B5A0(D_008730C4, 20.0f);
    func_003CA780(func_001ED970(D_00872F48), s->uA48 / 200.0f);
    s32 b = D_0087F7D4[0] == 1;
    if (b) {
        F8 z(0, 0);
        s->uA2C = func_00298870(s->uA28, 5);
        func_00298E00(s->uA28, s->uA2C, z);
        func_00298C50(s->uA28, s->uA2C, 1);
    } else {
        func_00279210(s, 1);
    }
    s->u10F0 = D_0099EB34->Play(s->u520);
    s->uB80 = D_00872F48->v110;
    s->uB90 = s->uB80;
    s->uBA0 = s->uB90;
    s->uB78 = 0;
}
