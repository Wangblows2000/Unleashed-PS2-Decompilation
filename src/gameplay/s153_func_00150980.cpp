#include "common.h"
extern "C" int func_00150980(void* self, u32* p) {
  u32 v = p[0];
  if ((v & 0x01000000) && v == 0x05000004) {
    if (*(f32*)&p[1] == 0.0f) goto one;
  }
  if (p[1] == 0) {
one:
    return 1;
  }
  return 0;
}
