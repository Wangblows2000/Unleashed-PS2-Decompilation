#include "common.h"
class CVector_PHOENIX {
public:
    f32 x, y, z;
    virtual ~CVector_PHOENIX() {}
};
struct CD_DisplayerBase { char b[0x2C]; ~CD_DisplayerBase(); };
class UnkRef0_009841E0 { public: virtual ~UnkRef0_009841E0(); };
class UnkRef_009841E0 : public UnkRef0_009841E0 { public: u16 u4; s16 u6; };
class UnkM_009841E0 { public: virtual void a0(); virtual void a1(); };
struct UnkQ_009841E0 { u8 pad[0x10]; CVector_PHOENIX a, b, c, d; };
extern "C" void func_00985BC0(void* p);
struct T16G { s8 f; s32 n; };
extern T16G D_008742C8;
extern "C" u8 D_0099FE10[];
class UnkX_009841E0 {
public:
    char pad[0x1C];
    virtual ~UnkX_009841E0();
    virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4();
    virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9();
};
class UnkB2_009841E0 { public: char pad[0x28]; virtual void w0(); };
class CD_EnemyShotBase : public UnkX_009841E0, public UnkB2_009841E0 {
public:
    virtual ~CD_EnemyShotBase();
};
class BossHomingFeather : public CD_EnemyShotBase {
public:
    char p0[0x370 - 0x4C];
    UnkM_009841E0 m370;
    char p1[0xE70 - 0x374];
    CD_DisplayerBase me70;
    UnkRef_009841E0* pe9c;
    CVector_PHOENIX mea0;
    CVector_PHOENIX meb0;
    UnkQ_009841E0 mec0;
    char p2[0xF34 - 0xF10];
    u8 uf34;
    void Unreg() {
        if (uf34) {
            if (D_008742C8.n > 0) {
                if (--D_008742C8.n == 0) {
                    func_00985BC0(D_0099FE10);
                    D_008742C8.f = 0;
                }
                uf34 = 0;
            }
        }
    }
    virtual ~BossHomingFeather();
};
BossHomingFeather::~BossHomingFeather() {
    UnkRef_009841E0* r = pe9c;
    if (r) {
        if (r->u4) {
            if (--r->u6 == 0) delete r;
        }
        pe9c = 0;
    }
    UnkM_009841E0* m = &m370;
    m->a1();
    Unreg();
}
