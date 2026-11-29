#include "common.h"
class Cnt { public: long use; long weak; virtual void v0(); virtual void v1(); virtual void v2(); };
struct SC {
  Cnt* c;
  SC() {}
  SC(const SC& o) : c(o.c) { if (c) c->use++; }
  ~SC() { Cnt* x = c; if (x) { if (--x->use == 0) { x->v1(); if (--x->weak == 0) x->v2(); } } }
};
struct SP {
  void* p; SC sc;
  SP() {}
  SP(const SP& o) : p(o.p), sc(o.sc) {}
};
extern "C" void func_0010BD30(void*, const void*, int, int, f32, SP);
extern "C" {
SP func_0041F410(const int&, const int&);
int func_001ED750(void*, int, int);
void func_0041DDF0(void*);
extern char D_007F8300[];
extern void* D_00872F48;
}
extern "C" void func_0041DC30(char* t, int a1) {
  int s0 = func_001ED750(D_00872F48, 0, 0);
  int k;
  switch (*(u32*)(t + 0x1A0)) {
    default: case 0: k = 0; break;
    case 1: k = 2; break;
    case 2: k = 3; break;
    case 3: k = 4; break;
    case 4: k = 5; break;
    case 5: k = 6; break;
    case 6: k = 7; break;
  }
  func_0010BD30(t + 0x20, D_007F8300, 0x282, s0, 0.0f, SP((const SP&)func_0041F410(k, a1)));
  func_0041DDF0(t);
}
