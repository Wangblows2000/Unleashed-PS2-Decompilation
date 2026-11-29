#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
extern "C" {
C_0084A2C0 func_001DA790(void*, const C_0084A2C0&);
C_0084A2C0 func_000DB420(void*, const C_0084A2C0&);
C_0084A2C0 func_001F9D00(void*);
}
extern "C" void func_0041B630(char* t) {
  f32 a = 0.5f * *(f32*)(t + 0x19C);
  f32 b = 0.5f * *(f32*)(t + 0x1A0);
  func_000DB420(t + 0x1D0, func_001DA790(t + 0xC0, C_0084A2C0(-a, b, 0.0f)));
  func_000DB420(t + 0x1E0, func_001DA790(t + 0xC0, C_0084A2C0(-a, -b, 0.0f)));
  func_000DB420(t + 0x1F0, func_001DA790(t + 0xC0, C_0084A2C0(a, -b, 0.0f)));
  func_000DB420(t + 0x200, func_001DA790(t + 0xC0, C_0084A2C0(a, b, 0.0f)));
  func_000DB420(t + 0x1C0, func_001F9D00(t + 0xC0));
}
