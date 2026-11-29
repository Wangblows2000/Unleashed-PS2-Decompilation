#include "common.h"
extern char* D_00872D94;
extern "C" int func_0010BB70(void* p);
extern "C" int func_001103A0() {
  char* p = D_00872D94;
  if (p == 0) return 0;
  return func_0010BB70(p + 0x20);
}
