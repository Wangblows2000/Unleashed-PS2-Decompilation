#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
struct RV { f32 x, y, z, w; };
extern "C" void func_001F97A0(RV*, const CVector&);
struct S70K { char p0[0x450]; u8 f450; char p1[0x13]; int f464; char p2[8]; f32 a[3]; f32 b[3]; f32 c[3]; f32 f494; char p3[0x18]; int f4B0; };
extern "C" void func_00299BA0(S70K* s) {
  RV r1, r2, r3;
  s->f450 = 0;
  s->f464 = 0;
  { CVector v(0.0f, 0.0f, 0.0f); func_001F97A0(&r1, v);
  s->a[0] = r1.x; s->a[1] = r1.y; s->a[2] = r1.z; }
  { CVector v(0.0f, 1.0f, 0.0f); func_001F97A0(&r2, v);
  s->b[0] = r2.x; s->b[1] = r2.y; s->b[2] = r2.z; }
  { CVector v(0.0f, 0.0f, 1.0f); func_001F97A0(&r3, v);
  s->c[0] = r3.x; s->c[1] = r3.y; s->c[2] = r3.z; }
  s->f494 = -1.0f;
  s->f4B0 = 0;
}
