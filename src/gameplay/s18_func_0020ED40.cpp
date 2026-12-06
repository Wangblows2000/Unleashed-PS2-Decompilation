#include "common.h"
class B { public: char pad[0x114]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); };
struct S { char pad[0x2C0]; B** arr; s32 n; };
extern "C" void CAnalysisPad_vfunc02(void*);
extern "C" void CPadControl_vfunc02(S* s) {
    CAnalysisPad_vfunc02(s);
    for (int i = 0; i < 4; i++) s->arr[i]->v10();
    s->n = 0;
}
/* CPadControl_vfunc02 was func_0020ED40 (address 0x0020ED40); evidence: analysis/naming/names.csv */
