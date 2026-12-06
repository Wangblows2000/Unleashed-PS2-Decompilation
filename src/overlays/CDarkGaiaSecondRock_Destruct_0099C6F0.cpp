#include "common.h"
extern "C" void func_000D6BF0(void*);
extern "C" void func_00995480(void*);
extern s32 D_00874488;
extern u8 D_00874484;
extern "C" u8 D_009A0370[];
class CVector_GAIA_2ND { public: f32 x, y, z; virtual ~CVector_GAIA_2ND() {} };
struct S5A0 { char pad[0x10]; CVector_GAIA_2ND a; CVector_GAIA_2ND b; CVector_GAIA_2ND c; };
class R { public: virtual ~R(); u16 u4; s16 u6; };
class A1 { public: char pad1[0x1C]; virtual ~A1(); virtual void a1(); virtual void a2(); virtual void a3();
    virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); };
class A2 { public: char pad2[0x28]; virtual void w0(); };
class CD_Enemy : public A1, public A2 { public: ~CD_Enemy(); };
class CDarkGaiaSecondRock : public CD_Enemy {
public:
    char pad3[0x590 - 0x4C];
    u8 b590;
    char pad4[0x5A0 - 0x591];
    S5A0 m5A0;
    char pad5[0x5F0 - 0x5E0];
    R* p5F0;
    ~CDarkGaiaSecondRock();
    static void operator delete(void* p) { func_000D6BF0(p); }
};
CDarkGaiaSecondRock::~CDarkGaiaSecondRock() {
    R* p = p5F0;
    if (p) {
        if (p->u4 != 0) {
            if (--p->u6 == 0) delete p;
        }
        p5F0 = 0;
    }
    if (b590 && D_00874488 > 0) {
        if (--D_00874488 == 0) {
            func_00995480(D_009A0370);
            D_00874484 = 0;
        }
        b590 = 0;
    }
}
