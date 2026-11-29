#include "common.h"
extern "C" void* func_000D6BD0(u32 n);
struct T84A3 { f32 v[3]; };
struct T84Nm { const char* s; T84Nm(const char* p) : s(p) {} };
extern "C" T84A3 D_0075F350;
extern "C" T84A3 D_0075F360;
extern "C" char D_007A9978[];
extern "C" char D_007A99C8[];
class C_0084A930 {
public:
    C_0084A930() {}
    virtual void v0();
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
class C_00853D20 : public C_0084A930 {
public:
    f32 x, y, z;
    u8 b10;
    char pad11[7];
    C_00853D20(T84A3 a) : x(a.v[0]), y(a.v[1]), z(a.v[2]) { b10 = 1; }
    virtual void v0();
};
class C_00853D10 : public C_0084A930 {
public:
    f32 x, y, z;
    u8 b10;
    char pad11[7];
    C_00853D10(T84A3 a) : x(a.v[0]), y(a.v[1]), z(a.v[2]) { b10 = 1; }
    virtual void v0();
};
extern "C" void func_0010C250(void* p, T84Nm n, C_0084A930* o);
extern "C" void func_002F7EA0(void* self, void* p) {
    {
        T84Nm n(D_007A9978);
        func_0010C250(p, n, new C_00853D20(D_0075F350));
    }
    {
        T84Nm n(D_007A99C8);
        func_0010C250(p, n, new C_00853D10(D_0075F360));
    }
}
