#include "common.h"
struct S { char pad[0x37C]; void* o; };
extern "C" int func_0018FD90(S* s);
extern "C" int func_001788D0(void* o, int k);
extern "C" bool func_0018BB40(S* s) {
  if (func_0018FD90(s)) return false;
  return !func_001788D0(s->o, 0x13);
}
