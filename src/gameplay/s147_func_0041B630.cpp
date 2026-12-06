#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
extern "C" {
CVector func_001DA790(void*, const CVector&);
CVector func_000DB420(void*, const CVector&);
CVector func_001F9D00(void*);
}
extern "C" void func_0041B630(char* t) {
  f32 a = 0.5f * *(f32*)(t + 0x19C);
  f32 b = 0.5f * *(f32*)(t + 0x1A0);
  func_000DB420(t + 0x1D0, func_001DA790(t + 0xC0, CVector(-a, b, 0.0f)));
  func_000DB420(t + 0x1E0, func_001DA790(t + 0xC0, CVector(-a, -b, 0.0f)));
  func_000DB420(t + 0x1F0, func_001DA790(t + 0xC0, CVector(a, -b, 0.0f)));
  func_000DB420(t + 0x200, func_001DA790(t + 0xC0, CVector(a, b, 0.0f)));
  func_000DB420(t + 0x1C0, func_001F9D00(t + 0xC0));
}
