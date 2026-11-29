#include "common.h"
class C_0086DC28 {
public:
    f32 x, y, z;
    virtual ~C_0086DC28() {}
};
extern "C" void func_000D6BF0(void*);
class CD_00992D80 { public: virtual ~CD_00992D80(); };
class C_0086D810 : public CD_00992D80 { public: virtual ~C_0086D810() {} };
class C_0086DA90 : public C_0086D810 {
public:
    char p0[0x80 - 0x4];
    C_0086DC28 m80;
    C_0086DC28 m90;
    char p1[0x10];
    C_0086DC28 mb0;
    C_0086DC28 mc0;
    C_0086DC28 md0;
    C_0086DC28 me0;
    char p2[0x10];
    C_0086DC28 m100;
    C_0086DC28 m110;
    virtual ~C_0086DA90();
    void operator delete(void* p) { func_000D6BF0(p); }
};
C_0086DA90::~C_0086DA90() {}
