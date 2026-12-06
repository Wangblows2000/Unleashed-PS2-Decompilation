#include "common.h"
class B { public: char pad[0x114]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual ~B(); };
struct H { char pad[0x2C0]; B** arr; };
extern "C" void func_000D6700(void*);
extern "C" void CAnalysisPad_vfunc03(void*);
extern "C" void CPadControl_vfunc03(H* h) {
  for (int i = 0; i < 4; i++) {
    int j = i << 2;
    B* o = *(B**)((char*)h->arr + j);
    if (o) {
      delete *(B**)((char*)h->arr + j);
      *(B**)((char*)h->arr + j) = 0;
    }
  }
  if (h->arr) { func_000D6700(h->arr); h->arr = 0; }
  CAnalysisPad_vfunc03(h);
}
/* CPadControl_vfunc03 was func_0020EA50 (address 0x0020EA50); evidence: analysis/naming/names.csv */
