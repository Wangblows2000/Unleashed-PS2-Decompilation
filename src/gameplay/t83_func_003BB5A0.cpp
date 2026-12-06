#include "common.h"
extern "C" void func_000D6700(void* p);
extern "C" void func_000D6BF0(void* p);
class CVector {
public:
    f32 x, y, z;
    virtual ~CVector() {}
};
struct M3BB5A0 { char pad[0x10]; CVector v; ~M3BB5A0() {} };
class UnkVirt_003BB5A0 { public: char pad[0x18]; virtual ~UnkVirt_003BB5A0(); };
class CD_000E45D0 {
public:
    char pad[0x1C];
    virtual ~CD_000E45D0();
    void operator delete(void* p) { func_000D6BF0(p); }
};
#define V4(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d();
class CParticleState : public CD_000E45D0 {
public:
    virtual ~CParticleState() { v12(); }
    V4(1) V4(2) virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12();
};
class CSonicEffectTraceLine : public CParticleState {
public:
    char pad20[0x10];
    M3BB5A0 m30;
    char pad50[0x10];
    void* p60;
    void* p64;
    void* p68;
    char pad6C[4];
    UnkVirt_003BB5A0* p70;
    virtual ~CSonicEffectTraceLine();
};
CSonicEffectTraceLine::~CSonicEffectTraceLine() {
    if (p68) { func_000D6700(p68); p68 = 0; }
    if (p64) { func_000D6700(p64); p64 = 0; }
    if (p60) { func_000D6700(p60); p60 = 0; }
    if (p70) { delete p70; p70 = 0; }
}
