#include "common.h"
class C_0084A2C0;
extern "C" void func_001F9760(C_0084A2C0*, void*);
extern "C" void func_001F94C0(C_0084A2C0*);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(void* p) { func_001F9760(this, p); } C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
extern "C" {
V func_001F9D00(void*);
V func_000ED2F0(const V&, const V&);
V func_000DB420(void*, const V&);
f32 func_001F93A0(const V&);
V func_0016F6D0(f32, const V&);
void func_001F92E0(void*, const V&);
void func_001F9D70(void*, const V&);
int func_001F81F0(const V&, f32);
void* func_000D6BD0(unsigned);
void func_0041DC30(void*, int);
extern char* D_00872F48;
extern f32 D_00870074;
}
class CC_0041EEF0 { public: char pad[0x180]; CC_0041EEF0(const V&, int); static void* operator new(unsigned n) { return func_000D6BD0(n); } };
extern "C" void func_0041E470(char* t) {
  V c0(D_00872F48 + 0xF0);
  V b0 = func_001F9D00(t + 0xC0);
  V a0;
  func_000DB420(&a0, func_000ED2F0(c0, b0));
  if (func_001F93A0(a0) < 0.5f) {
    func_000DB420(&b0, c0);
  } else {
    func_001F92E0(&b0, func_0016F6D0(D_00870074, a0));
  }
  func_001F9D70(t + 0xC0, b0);
  if (func_001F81F0(func_001F9D00(t + 0xC0), *(f32*)(t + 0x1A8))) {
    new CC_0041EEF0(func_001F9D00(t + 0xC0), *(int*)(t + 0x1A0));
    func_0041DC30(t, *(int*)(t + 0x1B0));
    *(u16*)(t + 4) |= 1;
    return;
  }
}
