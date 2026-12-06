#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" {
void func_00290160(void*, void*, int);
C_0084A2C0 func_000DB420(void*, const C_0084A2C0&);
f32 func_001EC4E0(f32);
C_0084A2C0 func_0016F6D0(const C_0084A2C0&, f32);
}
struct S70X { u8 on; char p[3]; int n; };
extern "C" void CNNExtractMotion_vfunc01(S70X* s, int k, f32 f) {
  if (s->on) {
    if (s->n > 0) {
      char* q = (char*)s + 0x40;
      func_00290160(s, q, k);
      func_000DB420((char*)s + 0x20, *(C_0084A2C0*)(q + 0x30));
      f32 r = func_001EC4E0(f);
      func_000DB420((char*)s + 0x30, func_0016F6D0(*(C_0084A2C0*)(q + 0x30), 1.0f / r));
    }
  }
}
/* CNNExtractMotion_vfunc01 was func_0028FF60 (address 0x0028FF60); evidence: analysis/naming/names.csv */
