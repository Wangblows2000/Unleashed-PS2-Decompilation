#include "common.h"
extern "C" void func_000D6BF0(void*);
extern "C" void func_0017D770(void*);
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
class C_0084A630 { public: int a; char pad[8]; virtual ~C_0084A630() {} };
class C_0084A640 : public C_0084A630 { public: virtual ~C_0084A640() {} };
struct B2_00432490 { int a; int n; void* d; ~B2_00432490() { func_0017D770(this); if (d) func_000D6BF0(d); } };
struct B1_00432490 : B2_00432490 { ~B1_00432490() {} };
struct M_00432490 : B1_00432490 { ~M_00432490() {} };
class C_00859278 : public C_0084A640 {
public:
    M_00432490 m;
    int pad1C;
    C_0084A2C0 v20, v30, v40, v50;
    virtual ~C_00859278();
    static void operator delete(void* p) { func_000D6BF0(p); }
};
C_00859278::~C_00859278() {}
