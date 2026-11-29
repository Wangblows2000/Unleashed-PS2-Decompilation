#include "common.h"
extern "C" void* func_000D6BD0(u32 n);
struct T62A3 { f32 v[3]; };
struct T62Nm { const char* s; T62Nm(const char* p) : s(p) {} };
extern "C" T62A3 D_0075B208;
extern "C" char D_007B7568[];
class C_0084A930 {
public:
    C_0084A930() {}
    virtual void v0();
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
class C_0084E070 : public C_0084A930 {
public:
    f32 x, y, z;
    u8 b10;
    char pad11[7];
    C_0084E070(T62A3 a) : x(a.v[0]), y(a.v[1]), z(a.v[2]) { b10 = 1; }
    virtual void v0();
};
extern "C" void func_0010C250(void* p, T62Nm n, C_0084A930* o);
extern "C" void func_001B6FF0(void* self, void* p) {
    T62Nm n(D_007B7568);
    func_0010C250(p, n, new C_0084E070(D_0075B208));
}
