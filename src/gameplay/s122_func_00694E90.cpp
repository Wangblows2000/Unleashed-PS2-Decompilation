#include "common.h"
struct CC_001F94C0 { f32 x, y, z; CC_001F94C0(); };
class C_0084A2C0 { public: CC_001F94C0 m; virtual ~C_0084A2C0() {} C_0084A2C0() {} };
class CC_00163E30 { public: virtual void v0() {} CC_00163E30(); };
class C_0084B4B0 : public CC_00163E30 { public: char pad8[0x58]; virtual void v0() {} virtual void v1() {} C_0084B4B0() {} };
class C_0084BD20 : public C_0084B4B0 { public: long m60; virtual void v0() {} virtual void v1() {} virtual void v2() {} C_0084BD20() { m60 = 0; } };
class C_00861EB0 : public C_0084BD20 {
public:
    char pad68[8];
    C_0084A2C0 a; char p80[0x10]; C_0084A2C0 b; char pA0[0x10]; C_0084A2C0 c, d, e;
    virtual void v0() {} virtual void v1() {} virtual void v2() {} virtual void v3() {}
    C_00861EB0();
};
C_00861EB0::C_00861EB0() {}
