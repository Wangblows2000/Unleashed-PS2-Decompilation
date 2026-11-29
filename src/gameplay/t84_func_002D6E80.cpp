#include "common.h"
extern "C" void* func_000D6BD0(u32 n);
struct T84A3 { f32 v[3]; };
struct T84Nm { const char* s; T84Nm(const char* p) : s(p) {} };
extern "C" T84A3 D_0075F150;
extern "C" T84A3 D_0075F160;
extern "C" char D_007B3D68[];
extern "C" char D_007B3CC8[];
class C_0084A930 {
public:
    C_0084A930() {}
    virtual void v0();
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
class C_00853110 : public C_0084A930 {
public:
    f32 x, y, z;
    u8 b10;
    char pad11[7];
    C_00853110(T84A3 a) : x(a.v[0]), y(a.v[1]), z(a.v[2]) { b10 = 1; }
    virtual void v0();
};
class C_00853100 : public C_0084A930 {
public:
    f32 x, y, z;
    u8 b10;
    char pad11[7];
    C_00853100(T84A3 a) : x(a.v[0]), y(a.v[1]), z(a.v[2]) { b10 = 1; }
    virtual void v0();
};
extern "C" void func_0010C250(void* p, T84Nm n, C_0084A930* o);
extern "C" void func_002D6E80(void* self, void* p) {
    {
        T84Nm n(D_007B3D68);
        func_0010C250(p, n, new C_00853110(D_0075F150));
    }
    {
        T84Nm n(D_007B3CC8);
        func_0010C250(p, n, new C_00853100(D_0075F160));
    }
}
