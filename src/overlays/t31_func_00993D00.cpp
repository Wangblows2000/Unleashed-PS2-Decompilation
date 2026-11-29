#include "common.h"
extern "C" {
void* func_000D6BD0(unsigned);
void func_000D15C0(void*);
void func_00985540(void*, void*, void*);
}
void* operator new(unsigned n) { return func_000D6BD0(n); }
class CC_00163E30 { public: CC_00163E30(); virtual void v0(); virtual void v1(); virtual void v2(); virtual ~CC_00163E30() {} char pad[0x74]; };
class C_0086EBD0 : public CC_00163E30 { public: virtual ~C_0086EBD0() {} };
class C_0086EBA0 : public C_0086EBD0 { public: int a; char pad2[0x88 - 0x7C]; C_0086EBA0() { a = -1; } virtual ~C_0086EBA0() {} };
class C_0086F030 { public: long use; long weak; C_0086F030() { use = 1; weak = 1; } virtual ~C_0086F030() {} };
class C_0086F1B0 : public C_0086F030 { public: C_0086EBA0* p; C_0086F1B0(C_0086EBA0* q) { p = q; } virtual ~C_0086F1B0() {} };
class C_0086F000 { public: virtual ~C_0086F000() {} };
class C_0086EFF0 : public C_0086F000 { public: virtual ~C_0086EFF0() { func_000D15C0(this); } };
struct SP { C_0086EBA0* p; C_0086F030* c; };
extern "C" void func_00993D00(SP* s) {
  C_0086EBA0* p = new C_0086EBA0;
  s->p = p;
  s->c = 0;
  s->c = new C_0086F1B0(p);
  if (!s->c) {
    delete p;
    C_0086EFF0 e;
  }
  func_00985540(&s->c, p, p);
}
