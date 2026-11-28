// Family template Generated (w14 gen2): MW C++ destructor of C_0085BF00 with base CD_001089E0 (K9 layout)
// body: func_004C34E0(this); func_004C33D0(this); func_004C3100(this)
// members: arr@0x1B0, arr@0x210, arr@0x258. Concrete addresses; class names are placeholders.
// SYMBOL: __dt__10C_0085BF00Fv
#include "common.h"
extern "C" void func_004C34E0(void* self);
extern "C" void func_004C33D0(void* self);
extern "C" void func_004C3100(void* self);
struct CD_003D7AE0 { u8 d[32]; ~CD_003D7AE0(); };
struct CD_000DA130 { u8 d[24]; ~CD_000DA130(); };
struct CD_003D8580 { u8 d[16]; ~CD_003D8580(); };
struct UnkP_X {
    u8 unk0[0x1C];
    virtual ~UnkP_X();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
    virtual void unk_v4();
    virtual void unk_v5();
    virtual void unk_v6();
    virtual void unk_v7();
    virtual void unk_v8();
    virtual void unk_v9();
    u8 unk1[0x28];
};
struct UnkQ_X {
    virtual ~UnkQ_X();
};
#ifndef DEF_CD_001089E0
#define DEF_CD_001089E0
struct CD_001089E0 : UnkP_X, UnkQ_X {
    virtual ~CD_001089E0();
};
#endif
struct C_0085BF00 : CD_001089E0 {
    u8 pad0[0x164];
    CD_003D7AE0 a1B0[3];
    CD_000DA130 a210[3];
    CD_003D8580 a258[3];
    virtual ~C_0085BF00();
};
C_0085BF00::~C_0085BF00() {
    func_004C34E0(this);
    func_004C33D0(this);
    func_004C3100(this);
}
