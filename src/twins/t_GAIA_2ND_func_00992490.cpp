#include "common.h"
extern "C" {
void HeapStack_Push(int);
void HeapStack_Pop();
void* func_000D6BD0(unsigned);
void func_000D15C0(void*);
void func_00985540(void*, void*, void*);
}
void* operator new(unsigned n) { return func_000D6BD0(n); }
class C_0086EFB8 { public: int a; char pad[8]; C_0086EFB8() { a = 0; } virtual ~C_0086EFB8() {} };
class C_0086EFA8 : public C_0086EFB8 { public: virtual ~C_0086EFA8() {} };
class C_0086F398 : public C_0086EFA8 { public: f32 b; C_0086F398(f32 v) { b = v; } virtual ~C_0086F398() {} };
class C_0086F030 { public: long use; long weak; C_0086F030() { use = 1; weak = 1; } virtual ~C_0086F030() {} };
class C_0086F380 : public C_0086F030 { public: C_0086F398* p; C_0086F380(C_0086F398* q) { p = q; } virtual ~C_0086F380() {} };
class C_0086F000 { public: virtual ~C_0086F000() {} };
class C_0086EFF0 : public C_0086F000 { public: virtual ~C_0086EFF0() { func_000D15C0(this); } };
struct SP { C_0086F398* p; C_0086F030* c; };
extern "C" void func_00992490(SP* s, f32* f) {
  HeapStack_Push(2);
  C_0086F398* p = new C_0086F398(*f);
  HeapStack_Pop();
  s->p = p;
  s->c = 0;
  s->c = new C_0086F380(p);
  if (!s->c) {
    delete p;
    C_0086EFF0 e;
  }
  func_00985540(&s->c, p, p);
}
