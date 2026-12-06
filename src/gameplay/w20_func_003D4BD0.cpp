// or chain then two virtual calls
// Names unknown.
#include "common.h"
struct O {  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); int w4; int w8; };
extern "C" int func_004CA990();
extern "C" int func_00462130();
extern "C" void MScenario_vfunc04(O* o) {
    if (o->w8 == 2 || func_004CA990() || func_00462130()) {
        o->v19();
        o->v20();
    }
}
/* MScenario_vfunc04 was func_003D4BD0 (address 0x003D4BD0); evidence: analysis/naming/names.csv */
