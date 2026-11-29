#include "common.h"
extern "C" int func_0047D8A0();
extern "C" int func_0047DAA0(int);
extern "C" u8 D_007F27E0[];
extern "C" u8* func_003C80D0() {
  s8 k = func_0047DAA0(func_0047D8A0());
  if (k == 0) return D_007F27E0 + 0x08;
  if (k == 1) return D_007F27E0 + 0x18;
  if (k == 2) return D_007F27E0 + 0x28;
  if (k == 3) return D_007F27E0 + 0x38;
  if (k == 4) return D_007F27E0 + 0x48;
  if (k == 5) return D_007F27E0 + 0x58;
  if (k == 6) return D_007F27E0 + 0x68;
  return D_007F27E0;
}
