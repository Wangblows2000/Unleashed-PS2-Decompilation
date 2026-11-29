#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
struct P {
    u8 a;
    u8 b;
    f32 c;
    V v __attribute__((aligned(16)));
    f32 w0, w1, w2, w3;
};
extern "C" P D_00885580;
class CC_00163E30 {
public:
    virtual void v0();
    CC_00163E30();
    char pad[0x58];
};
class C_0084AC40 : public CC_00163E30 {
public:
    C_0084AC40() {}
    virtual void v0();
};
class C_0084AC70 : public C_0084AC40 {
public:
    C_0084AC70() {}
    virtual void v0();
};
class C_00852940 : public C_0084AC70 {
public:
    u8 b5C;
    P m60;
    V v90;
    V vA0;
    char padB0[0x10];
    V vC0;
    V vD0;
    V vE0;
    V vF0;
    V v100;
    V v110;
    s32 f120;
    u8 b124;
    C_00852940();
    virtual void v0();
};
C_00852940::C_00852940() : b5C(0), m60(D_00885580), f120(0), b124(1) {}
