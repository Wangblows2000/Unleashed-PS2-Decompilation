#include "common.h"
class UnkVirt_003CFBE0 { public:
  char pad[0x1C]; virtual void v0(); virtual f32 v1();
  char pad2[0x1A0-0x20]; f32 a0; f32 a4; char pad3[0x1E4-0x1A8]; u8 flag; char pad4[7]; f32 out; };
extern "C" u64 func_00688688(f32);
extern "C" u64 func_0067A730(u64);
extern "C" u64 func_00688B18(u64, u64);
extern "C" u64 func_00688D68(u64, u64);
extern "C" f32 func_00689188(u64);
extern "C" void func_003CFBE0(UnkVirt_003CFBE0* p) {
  u64 s0 = func_00688B18(0x4010000000000000ULL, func_0067A730(func_00688688(p->a4)));
  s0 = func_00688D68(s0, func_00688688(p->a0));
  u64 t = func_00688B18(s0, func_00688688(p->v1()));
  p->out = func_00689188(t);
  if (p->a4 < 0.0f) p->flag = 0;
  else p->flag = 1;
}
