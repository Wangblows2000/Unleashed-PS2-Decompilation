#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
struct CD_DisplayerBase { char b[0x2C]; ~CD_DisplayerBase(); };
class UnkRef0_008DA570 { public: virtual ~UnkRef0_008DA570(); };
class UnkRef_008DA570 : public UnkRef0_008DA570 { public: u16 u4; s16 u6; };
class UnkM_008DA570 { public: virtual void a0(); virtual void a1(); };
struct UnkQB_008DA570 { u8 pad[0x10]; CVector_ENM_DAY a; };
struct UnkQ_008DA570 : public UnkQB_008DA570 { u8 pad20[0x60 - 0x20]; CVector_ENM_DAY b, c; };
extern "C" void func_008D4320(void* p);
struct T24G { s8 f; s32 n; };
extern T24G D_00873FA4;
extern "C" u8 D_00948480[];
class UnkX_008DA570 {
public:
    char pad[0x1C];
    virtual ~UnkX_008DA570();
    virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4();
    virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9();
};
class UnkB2_008DA570 { public: char pad[0x28]; virtual void w0(); };
class CD_EnemyShotBase : public UnkX_008DA570, public UnkB2_008DA570 {
public:
    virtual ~CD_EnemyShotBase();
};
class EnmAirCannonShot : public CD_EnemyShotBase {
public:
    char p0[0x370 - 0x4C];
    UnkM_008DA570 m370;
    char p1[0xE70 - 0x374];
    u8 ue70;
    char p1b[0xE80 - 0xE71];
    UnkQ_008DA570 me80;
    char p2[0xF20 - 0xF00];
    CD_DisplayerBase mf20;
    UnkRef_008DA570* pf4c;
    CVector_ENM_DAY mf50;
    CVector_ENM_DAY mf60;
    void Unreg() {
        if (ue70) {
            if (D_00873FA4.n > 0) {
                if (--D_00873FA4.n == 0) {
                    func_008D4320(D_00948480);
                    D_00873FA4.f = 0;
                }
                ue70 = 0;
            }
        }
    }
    virtual ~EnmAirCannonShot();
};
EnmAirCannonShot::~EnmAirCannonShot() {
    UnkRef_008DA570* r = pf4c;
    if (r) {
        if (r->u4) {
            if (--r->u6 == 0) delete r;
        }
        pf4c = 0;
    }
    UnkM_008DA570* m = &m370;
    m->a1();
    Unreg();
}
