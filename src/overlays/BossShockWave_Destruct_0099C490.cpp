#include "common.h"
extern "C" void func_000D6BF0(void*);
extern "C" void func_001ECFC0(void* a, void* p);
extern "C" void func_00985BC0(void* p);
extern void* D_00872F48;
extern s32 D_008742F0;
extern u8 D_008742EC;
extern "C" u8 D_009A01C0[];
class CVector_PHOENIX { public: f32 x, y, z; virtual ~CVector_PHOENIX() {} };
class V { public: virtual ~V(); };
class R { public: virtual ~R(); u16 u4; s16 u6; };
struct CD_DisplayerBase { char b[0x2C]; ~CD_DisplayerBase(); };
class A1 { public: char pad1[0x1C]; virtual ~A1(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); };
class A2 { public: char pad2[0x28]; virtual void w0(); };
class CD_Enemy : public A1, public A2 { public: ~CD_Enemy(); };
class BossShockWave : public CD_Enemy {
public:
    char p0[0x590 - 0x4C];
    CD_DisplayerBase m590;
    R* p5bc;
    char p2[0x5D0 - 0x5C0];
    CVector_PHOENIX m5d0;
    char p3[0x5F8 - 0x5E0];
    V* p5f8;
    u8 u5fc;
    ~BossShockWave();
    static void operator delete(void* p) { func_000D6BF0(p); }
};
BossShockWave::~BossShockWave() {
    if (p5f8) {
        func_001ECFC0(D_00872F48, p5f8);
        if (p5f8) {
            delete p5f8;
            p5f8 = 0;
        }
        R* p = p5bc;
        if (p) {
            if (p->u4 != 0) {
                if (--p->u6 == 0) delete p;
            }
            p5bc = 0;
        }
    }
    if (u5fc) {
        if (D_008742F0 > 0) {
            if (--D_008742F0 == 0) {
                func_00985BC0(D_009A01C0);
                D_008742EC = 0;
            }
            u5fc = 0;
        }
    }
}
