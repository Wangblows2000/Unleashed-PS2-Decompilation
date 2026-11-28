#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_00176C80(void*, s32);
class CC_00163E30 { public: virtual void v0() {} CC_00163E30(); };
class C_0084B4B0 : public CC_00163E30 { public: virtual void v0() {} C_0084B4B0() {} };
class C_0084BD20 : public C_0084B4B0 { public: char pad[0x5C]; long f60; char pad2[8]; virtual void v0() {} C_0084BD20() { f60 = 0; } };
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} C_0084A2C0() { func_001F94C0(this); } };
class C_0084DF70 : public C_0084BD20 { public: C_0084A2C0 vec; virtual void v0() {} C_0084DF70(); };
C_0084DF70::C_0084DF70() { func_00176C80(this, 1); }
