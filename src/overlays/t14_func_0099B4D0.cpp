#include "common.h"
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    virtual ~CVector_KEEPER() {}
};
struct A1 {
    char pad[0x1C];
    virtual ~A1();
    virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4();
    virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9();
};
struct A2 { char pad[0x28]; virtual void b0(); };
class CD_Enemy : public A1, public A2 {
public:
    ~CD_Enemy();
};
struct CD_DisplayerBase { char pad[0x2C]; ~CD_DisplayerBase(); };
struct RB { virtual ~RB(); };
struct R : public RB { u16 a; s16 c; };
struct V { virtual ~V(); };
struct S5D0 { u8 pad[0x10]; CVector_KEEPER v0; CVector_KEEPER v1; u8 tail[0x10]; };
extern "C" void* D_00872F48;
extern "C" s32 D_008744C8;
extern "C" s8 D_008744C4;
extern "C" u8 D_0099F7D0[];
extern "C" void func_001ECFC0(void*, V*);
extern "C" void func_00992E20(void*);
extern "C" void func_000D6BF0(void*);
static inline void dec() {
    if (D_008744C8 <= 0) return;
    if (--D_008744C8 == 0) {
        func_00992E20(D_0099F7D0);
        D_008744C4 = 0;
    }
}
static inline void rel(R* p) {
    if (p != 0 && p->a != 0 && --p->c == 0) delete p;
}
class BossDarkGaiaThonicThunder : public CD_Enemy {
public:
    char p0[0x590 - 0x4C];
    CD_DisplayerBase m590;
    R* m5BC;
    V* m5C0;
    u8 p5C4[0xC];
    S5D0 m5D0;
    CVector_KEEPER v610;
    u8 p620[0x18];
    u8 u638;
    virtual ~BossDarkGaiaThonicThunder();
    static void operator delete(void* p) { func_000D6BF0(p); }
};
BossDarkGaiaThonicThunder::~BossDarkGaiaThonicThunder() {
    if (m5C0) {
        func_001ECFC0(D_00872F48, m5C0);
        if (m5C0) {
            delete m5C0;
            m5C0 = 0;
        }
        m5C0 = 0;
        R* p = m5BC;
        if (p) {
            if (p->a != 0) {
                if (--p->c == 0) delete p;
            }
            m5BC = 0;
        }
    }
    if (u638) {
        if (D_008744C8 > 0) {
            if (--D_008744C8 == 0) {
                func_00992E20(D_0099F7D0);
                D_008744C4 = 0;
            }
            u638 = 0;
        }
    }
}
