#include "common.h"
extern "C" void func_000D6BF0(void* p);
struct CD_000F78D0 { virtual ~CD_000F78D0(); char pad[0x8C]; };
class C_0084AC70 : public CD_000F78D0 { public: virtual ~C_0084AC70() {} };
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
class C_00854BD0 : public C_0084AC70 {
public:
    C_0084A2C0 m0, m1, m2, m3, m4;
    virtual ~C_00854BD0();
    static void operator delete(void* p) { func_000D6BF0(p); }
};
C_00854BD0::~C_00854BD0() {}
