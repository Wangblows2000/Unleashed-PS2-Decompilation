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
struct S5D0 { CVector_KEEPER v0; CVector_KEEPER v1; u8 tail[0x40]; };
extern "C" void* D_00872F48;
extern "C" s32 D_008744D0;
extern "C" s8 D_008744CC;
extern "C" u8 D_0099F810[];
extern "C" void func_001ECFC0(void*, V*);
extern "C" void func_00992E20(void*);
extern "C" void func_000D6BF0(void*);
static inline void dec() {
    if (D_008744D0 <= 0) return;
    if (--D_008744D0 == 0) {
        func_00992E20(D_0099F810);
        D_008744CC = 0;
    }
}
static inline void rel(R* p) {
    if (p != 0 && p->a != 0 && --p->c == 0) delete p;
}
class BossDarkGaiaThonicShockWave : public CD_Enemy {
public:
    char p0[0x590 - 0x4C];
    CD_DisplayerBase m590;
    R* m5BC;
    u8 p5C0[0x10];
    S5D0 m5D0;
    CVector_KEEPER v630;
    u8 p640[4];
    V* m644;
    u8 p648[0x18];
    u8 u660;
    virtual ~BossDarkGaiaThonicShockWave();
    static void operator delete(void* p) { func_000D6BF0(p); }
};
BossDarkGaiaThonicShockWave::~BossDarkGaiaThonicShockWave() {
    if (m644) {
        func_001ECFC0(D_00872F48, m644);
        if (m644) {
            delete m644;
            m644 = 0;
        }
        R* p = m5BC;
        if (p) {
            if (p->a != 0) {
                if (--p->c == 0) delete p;
            }
            m5BC = 0;
        }
    }
    if (u660) {
        if (D_008744D0 > 0) {
            if (--D_008744D0 == 0) {
                func_00992E20(D_0099F810);
                D_008744CC = 0;
            }
            u660 = 0;
        }
    }
}
