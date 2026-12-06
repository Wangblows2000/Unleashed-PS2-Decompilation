#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" {
extern CVector D_007C2DD0;
void func_0067EB10(void*, void*, int);
CVector func_000DB420(void*, const CVector&);
}
struct S70Y { u8 on; char p[3]; int n; };
extern "C" void CNNExtractMotion_vfunc04(S70Y* s) {
  if (s->on) {
    if (s->n > 0) {
      char* b = (char*)s;
      func_0067EB10(b + 0x80, b + 0x40, 0x40);
      b[0x40] = 0;
      func_000DB420(b + 0x50, D_007C2DD0);
      func_000DB420(b + 0x60, D_007C2DD0);
      func_000DB420(b + 0x70, D_007C2DD0);
    }
  }
}
/* CNNExtractMotion_vfunc04 was func_002904A0 (address 0x002904A0); evidence: analysis/naming/names.csv */
