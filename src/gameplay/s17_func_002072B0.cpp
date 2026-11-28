#include "common.h"
extern "C" void func_001F9760(void*, void*);
extern char D_007C2DD0[];
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} char q[0x20]; C_0084A2C0(void* s) { func_001F9760(this, s); } };
class CC_00163E30 { public: virtual void v0() {} char pad[0x5C]; CC_00163E30(); };
class C_0084B4B0 : public CC_00163E30 { public: virtual void v0() {} C_0084B4B0() {} };
class C_0084BD20 : public C_0084B4B0 { public: virtual void v0() {} s64 z; char pad2[8]; C_0084BD20() : z(0) {} };
class C_0084FB60 : public C_0084BD20 {
public:
    C_0084A2C0 m1;
    virtual void v0() {}
    C_0084FB60();
};
C_0084FB60::C_0084FB60() : m1(D_007C2DD0) {}
