#include "common.h"
extern "C" void func_00517E30(void* d, void* s);
struct CVector_MORAY {
    f32 x, y, z;
    CVector_MORAY(const void* p) { func_00517E30(this, (void*)p); }
    CVector_MORAY(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~CVector_MORAY() {}
};
struct Q4 { f32 x; f32 y; f32 z; f32 w; };
struct E { Q4 q; CVector_MORAY v; f32 a; f32 b; u8 pad[0x30 - 0x28]; };
extern "C" void* func_000D6BD0(unsigned int);
struct CC_009A2150 {
    u8 pad[0x2A0];
    CC_009A2150(E*);
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct CC_0099B300 {
    u8 pad[0x2A0];
    CC_0099B300(const CVector_MORAY&);
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct S { u8 p0[0xDE8]; CC_0099B300* pDE8; CC_009A2150* p[4]; u8 pDFC[4]; E e[4]; };
extern "C" f32 D_009A37F0[];
struct F3 { f32 v[3]; };
extern "C" F3 D_009A3800[];
extern "C" F3 D_009A37E0;
extern "C" f32 func_0098D710(S*);
extern "C" void func_009A29A0(CC_009A2150*, f32);
extern "C" Q4 func_001F8AC0(const CVector_MORAY&, s32);
extern "C" CVector_MORAY func_00984220(CVector_MORAY*, const CVector_MORAY*);
extern "C" void func_009849C0(S* s) {
    for (u8 i = 0; i < 4; i++) {
        if (s->p[i] == 0) {
            s->e[i].q = func_001F8AC0(CVector_MORAY(0.0f, 1.0f, 0.0f), (s32)(182.04443f * D_009A37F0[i]));
            func_00984220(&s->e[i].v, &CVector_MORAY(&D_009A3800[i]));
            s->e[i].a = 1.0f;
            s->e[i].b = func_0098D710(s);
            s->p[i] = new CC_009A2150(&s->e[i]);
        } else {
            func_009A29A0(s->p[i], func_0098D710(s));
        }
    }
    if (s->pDE8 == 0) {
        s->pDE8 = new CC_0099B300(CVector_MORAY(&D_009A37E0));
    }
}
