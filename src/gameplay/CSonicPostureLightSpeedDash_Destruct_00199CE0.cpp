#include "common.h"
extern "C" void func_000D6BF0(void*);
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
struct CD_00175320 { char pad[4]; ~CD_00175320(); };
class CD_00169A80 { public: virtual ~CD_00169A80(); };
class CPlayerSpeedPostureBridge : public CD_00169A80 {
public:
    char pad[0x5C - 4];
    CD_00175320 m5C;
    virtual ~CPlayerSpeedPostureBridge() {}
};
struct UnkM_00199CE0 { char pad[0x10]; CVector v; ~UnkM_00199CE0() {} };
struct CD_0019CA30 { char pad[0x10]; ~CD_0019CA30(); };
struct UnkU_00199CE0 : public CD_0019CA30 { ~UnkU_00199CE0() {} };
struct UnkW_00199CE0 { UnkU_00199CE0 u; ~UnkW_00199CE0() {} };
class CSonicPostureLightSpeedDash : public CPlayerSpeedPostureBridge {
public:
    CVector v60;
    CVector v70;
    UnkM_00199CE0 m80;
    char padA0[0x10];
    UnkW_00199CE0 mB0;
    virtual ~CSonicPostureLightSpeedDash();
    void operator delete(void* p) { func_000D6BF0(p); }
};
CSonicPostureLightSpeedDash::~CSonicPostureLightSpeedDash() {}
