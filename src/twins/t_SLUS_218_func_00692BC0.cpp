#include "common.h"
extern "C" {
void HeapStack_Push(int);
void HeapStack_Pop();
void* func_000D6BD0(unsigned);
void func_000D15C0(void*);
void func_000E9D30(void*, void*, void*);
}
void* operator new(unsigned n) { return func_000D6BD0(n); }
class C_0084A630 { public: int a; char pad[8]; C_0084A630() { a = 0; } virtual ~C_0084A630() {} };
class C_0084A640 : public C_0084A630 { public: virtual ~C_0084A640() {} };
class C_00861DF8 : public C_0084A640 { public: f32 b; f32 c; C_00861DF8(f32 v, f32 w) { b = v; c = w; } virtual ~C_00861DF8() {} };
class C_0084A720 { public: long use; long weak; C_0084A720() { use = 1; weak = 1; } virtual ~C_0084A720() {} };
class C_00861DE0 : public C_0084A720 { public: C_00861DF8* p; C_00861DE0(C_00861DF8* q) { p = q; } virtual ~C_00861DE0() {} };
class C_0084A6A0 { public: virtual ~C_0084A6A0() {} };
class C_0084A6B0 : public C_0084A6A0 { public: virtual ~C_0084A6B0() { func_000D15C0(this); } };
struct SP { C_00861DF8* p; C_0084A720* c; };
extern "C" void func_00692BC0(SP* s, f32* f, f32* g) {
  HeapStack_Push(2);
  C_00861DF8* p = new C_00861DF8(*f, *g);
  HeapStack_Pop();
  s->p = p;
  s->c = 0;
  s->c = new C_00861DE0(p);
  if (!s->c) {
    delete p;
    C_0084A6B0 e;
  }
  func_000E9D30(&s->c, p, p);
}
