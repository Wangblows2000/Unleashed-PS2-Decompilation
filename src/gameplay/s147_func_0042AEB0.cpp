#include "common.h"
class C_0084A2C0;
extern "C" void func_001F94C0(C_0084A2C0*);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
struct H { int v; };
struct R { char b[16]; R() {} };
class T { public: char pad[0x1C]; virtual void v0(); virtual f32 v1(); };
extern "C" {
void* func_001ECFA0(void*);
void func_00201E80(H*, void*);
void func_001FA490(void*, void*);
V func_001F9D00(void*);
V func_000DB420(V*, const V&);
V func_000ED300(const V&, const V&);
int func_001FE690(const R&);
int func_001FE6E0(const R&);
int func_001FEF90(void*, int, int);
int func_00201E90(H*, V*, V*, V*, V*, int);
void func_001F9D70(void*, V*);
int func_0010D340(void*);
void func_0042B0A0(void*, f32);
extern void* D_00872F48;
extern void* D_00872FAC;
extern char D_0087F7B0[];
}
extern "C" void func_0042AEB0(T* t) {
  char* c = (char*)t;
  {
  H h;
  func_00201E80(&h, func_001ECFA0(D_00872F48));
  V d0, c0, b0, a0;
  func_001FA490(c + 0x1E0, c + 0xC0);
  func_000DB420(&b0, func_001F9D00(c + 0xC0));
  func_000DB420(&a0, func_000ED300(b0, V(0, -10000, 0)));
  if (func_00201E90(&h, &c0, &d0, &b0, &a0, func_001FEF90(D_00872FAC, func_001FE690(R()), func_001FE6E0(R()))))
    func_001F9D70(c + 0x1E0, &c0);
  func_001FA490((char*)D_00872F48 + 0x40, c + 0x1E0);
  }
  if (func_0010D340(D_0087F7B0)) { c[0x224] = 1; c[0x225] = 0; } else { c[0x224] = 0; c[0x225] = 0; }
  func_0042B0A0(t, t->v1());
}
