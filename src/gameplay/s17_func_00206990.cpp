#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} char q[0x20]; C_0084A2C0() { func_001F94C0(this); } };
class CC_00163E30 { public: virtual void v0() {} char pad[0x5C]; CC_00163E30(); };
class C_0084B4B0 : public CC_00163E30 { public: virtual void v0() {} C_0084B4B0() {} };
class C_0084BD20 : public C_0084B4B0 { public: virtual void v0() {} s64 z; char pad2[8]; C_0084BD20() : z(0) {} };
class C_0084FB30 : public C_0084BD20 {
public:
    C_0084A2C0 m1;
    C_0084A2C0 m2;
    virtual void v0() {}
    C_0084FB30();
};
C_0084FB30::C_0084FB30() {}