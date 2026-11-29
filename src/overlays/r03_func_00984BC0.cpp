#include "common.h"
extern "C" void func_00517E30(void* d, void* s);
struct C_0086CAC8 {
    f32 x, y, z;
    C_0086CAC8(const void* p) { func_00517E30(this, (void*)p); }
    C_0086CAC8(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~C_0086CAC8() {}
};
struct Q4 { f32 x; f32 y; f32 z; f32 w; };
struct E { Q4 q; C_0086CAC8 v; f32 a; f32 b; u8 pad[0x30 - 0x28]; };
extern "C" void* func_000D6BD0(unsigned int);
struct CC_009A2150 {
    u8 pad[0x2A0];
    CC_009A2150(E*);
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct S { u8 p0[0xDEC]; CC_009A2150* p[4]; u8 pDFC[4]; E e[4]; };
extern "C" f32 D_009A37F0[];
struct F3 { f32 v[3]; };
extern "C" F3 D_009A3800[];
extern "C" void func_0067ECC8(void*, s32, s32);
extern "C" Q4 func_001F8AC0(const C_0086CAC8&, s32);
extern "C" C_0086CAC8 func_00984220(C_0086CAC8*, const C_0086CAC8*);
extern "C" void func_00984BC0(S* s) {
    func_0067ECC8(s->p, 0, 0x10);
    for (u8 i = 0; i < 4; i++) {
        if (s->p[i] == 0) {
            s->e[i].q = func_001F8AC0(C_0086CAC8(0.0f, 1.0f, 0.0f), (s32)(182.04443f * D_009A37F0[i]));
            func_00984220(&s->e[i].v, &C_0086CAC8(&D_009A3800[i]));
            s->e[i].a = 1.0f;
            s->e[i].b = 60.0f;
            s->p[i] = new CC_009A2150(&s->e[i]);
        }
    }
}
