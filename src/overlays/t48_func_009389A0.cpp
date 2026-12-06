#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
struct CD_DisplayerBase { char b[0x2C]; ~CD_DisplayerBase(); };
class UnkRef0_009389A0 { public: virtual ~UnkRef0_009389A0(); };
class UnkRef_009389A0 : public UnkRef0_009389A0 { public: u16 u4; s16 u6; };
class UnkM_009389A0 { public: virtual void a0(); virtual void a1(); };
extern "C" void func_008D4320(void* p);
struct T48G { s8 f; s32 n; };
extern T48G D_00874118;
extern "C" u8 D_00948CA0[];
extern "C" u8 D_00948170[];
extern "C" u8 D_00948CC0[];
extern "C" void* D_00873234;
extern "C" s8 D_00873F90;
extern "C" void func_002AF3C0(void* p);
extern "C" void func_002AF400(void* p);
extern "C" void func_00539F80(void* p, void (*d)(void*), void* c);
extern "C" void func_002AFBD0(void* p, s32 id);
class UnkX_009389A0 {
public:
    char pad[0x1C];
    virtual ~UnkX_009389A0();
    virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4();
    virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9();
};
class UnkB2_009389A0 { public: char pad[0x28]; virtual void w0(); };
class CD_Enemy : public UnkX_009389A0, public UnkB2_009389A0 {
public:
    virtual ~CD_Enemy();
};
class EnmVerticalMissile : public CD_Enemy {
public:
    char p0[0x370 - 0x4C];
    UnkM_009389A0 m370;
    char p1[0x590 - 0x374];
    u8 u590;
    char p2[0x5E4 - 0x591];
    UnkRef_009389A0* p5e4;
    UnkRef0_009389A0* p5e8;
    UnkRef_009389A0* p5ec;
    CD_DisplayerBase m5f0;
    char p3[0x630 - 0x61C];
    CVector_ENM_DAY m630, m640, m650, m660, m670, m680;
    char p4[0x6A4 - 0x690];
    s32 u6a4;
    char p5[0xA10 - 0x6A8];
    CVector_ENM_DAY ma10;
    virtual ~EnmVerticalMissile();
};
EnmVerticalMissile::~EnmVerticalMissile() {
    UnkRef_009389A0* r = p5e4;
    if (r) {
        if (r->u4) {
            if (--r->u6 == 0) delete r;
        }
        p5e4 = 0;
    }
    r = p5ec;
    if (r) {
        if (r->u4) {
            if (--r->u6 == 0) delete r;
        }
    }
    if (p5e8) {
        if (p5e8) {
            delete p5e8;
            p5e8 = 0;
        }
    }
    if (u6a4 >= 0) {
        if (!D_00873234) {
            if (!D_00873F90) {
                func_002AF3C0(D_00948170);
                func_00539F80(D_00948170, func_002AF400, D_00948CC0);
                D_00873F90 = 1;
            }
            D_00873234 = D_00948170;
        }
        func_002AFBD0(D_00873234, u6a4);
        u6a4 = -1;
    }
    UnkM_009389A0* m = &m370;
    m->a1();
    if (u590) {
        if (D_00874118.n > 0) {
            if (--D_00874118.n == 0) {
                func_008D4320(D_00948CA0);
                D_00874118.f = 0;
            }
            u590 = 0;
        }
    }
}
