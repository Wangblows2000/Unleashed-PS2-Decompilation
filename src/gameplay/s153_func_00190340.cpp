#include "common.h"
struct S { char pad[0x37C]; void* o; char pad2[0x5F4 - 0x380]; f32 f; };
extern "C" int func_001788D0(void* o, int k);
extern "C" bool func_00190340(S* s) {
  if (!func_001788D0(s->o, 0x45)) return false;
  return !(s->f <= 0.0f);
}
