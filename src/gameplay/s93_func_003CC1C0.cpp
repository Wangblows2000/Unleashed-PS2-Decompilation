#include "common.h"
struct Q { char pad[0x12C0]; f32 b; f32 c; f32 a; };
struct O { char pad[0x50]; Q* q; };
extern "C" u8 D_00871E18;
extern "C" void func_003CC1C0(O* p, f32 f) {
  if (f > 3.0f) f = 3.0f;
  if (f < 0.0f) f = 0.0f;
  Q* q = p->q;
  f32 d = q->a - f;
  if (d > 0.0f) {
    f32* pb = &q->b;
    if (q->b > 0.0f) *pb = q->b + d;
    else *pb = d;
    if (D_00871E18) {
      q = p->q;
      f32* pc = &q->b;
      if (q->b > 1.0f) *pc = 1.0f;
    }
  }
  q = p->q;
  q->c = q->a;
  p->q->a = f;
}
