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
class C_0084A600 : public C_0084A630 { public: virtual ~C_0084A600() {} };
class C_00856CF8 : public C_0084A600 { public: u8 b; C_00856CF8() { b = 0; } virtual ~C_00856CF8() {} };
class C_0084A720 { public: long use; long weak; C_0084A720() { use = 1; weak = 1; } virtual ~C_0084A720() {} };
class C_00856CE0 : public C_0084A720 { public: C_00856CF8* p; C_00856CE0(C_00856CF8* q) { p = q; } virtual ~C_00856CE0() {} };
class C_0084A6A0 { public: virtual ~C_0084A6A0() {} };
class C_0084A6B0 : public C_0084A6A0 { public: virtual ~C_0084A6B0() { func_000D15C0(this); } };
struct SP { C_00856CF8* p; C_0084A720* c; };
extern "C" void func_003CDBF0(SP* s) {
  HeapStack_Push(2);
  C_00856CF8* p = new C_00856CF8;
  HeapStack_Pop();
  s->p = p;
  s->c = 0;
  s->c = new C_00856CE0(p);
  if (!s->c) {
    delete p;
    C_0084A6B0 e;
  }
  func_000E9D30(&s->c, p, p);
}
