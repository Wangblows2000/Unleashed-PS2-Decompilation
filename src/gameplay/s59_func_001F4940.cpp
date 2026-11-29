#include "common.h"
struct U { int p; u64 b __attribute__((packed)); } __attribute__((packed));
extern void* D_00872F70;
extern "C" int func_001F5010(void*);
extern "C" void func_0011AAD0(void*, u64);
extern "C" int func_00119F50(void*, int);
extern "C" void func_00119B60(void*, int);
extern "C" int func_001F4940(U* x, U* y) {
  int r = 0;
  if (func_001F5010(y) == 0x0A000020 || func_001F5010(y) == 0x01000001) {
    switch (*(int*)((char*)x + 4)) {
    case 0x0A000080: case 0x0A000020:
      func_0011AAD0(D_00872F70, x->b);
      func_0011AAD0(D_00872F70, y->b);
      if (func_00119F50(D_00872F70, -2) >= 0) {
        func_00119B60(D_00872F70, 1);
        return 1;
      }
      func_00119B60(D_00872F70, 1);
      break;
    default: break;
    }
  }
  return r;
}
