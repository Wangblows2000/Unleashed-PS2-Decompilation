#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32* a) : x(a[0]), y(a[1]), z(1.0f) {} virtual ~C_0084A2C0() {} };
class C_00853F48 { public: virtual void v0() {} C_0084A2C0* m; C_00853F48(f32* a); };
C_00853F48::C_00853F48(f32* a) { m = new C_0084A2C0(a); }
