#include "common.h"
extern "C" void func_000D6BF0(void*);
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
class CD_000F4F80 { public: virtual ~CD_000F4F80(); char pad[0x10]; };
class C_0084D790 : public CD_000F4F80 { public: virtual ~C_0084D790() {} };
class CD_0017D1C0 { public: char pad[0x18]; ~CD_0017D1C0(); };
class CD_00169AF0 { public: virtual ~CD_00169AF0(); char pad[0x64]; };
class C_0084BD20 : public CD_00169AF0 { public: virtual ~C_0084BD20() {} };
class UnkMid : public CD_0017D1C0 { public: ~UnkMid() {} };
class UnkM68 : public UnkMid { public: ~UnkM68() {} };
class C_0084FD00 : public C_0084BD20 {
public:
    UnkM68 m68;
    C_0084A2C0 m80, m90, ma0, mb0;
    char padc0[4];
    C_0084D790 mc4;
    virtual ~C_0084FD00() {}
    static void operator delete(void* p) { func_000D6BF0(p); }
};
extern "C" void s75_use(C_0084FD00* p) { delete p; }
