#include "common.h"
class UnkVirt_002168C0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); };
extern "C" s32 func_002162B0(void*);
extern "C" s32 func_004CA990(...);
extern "C" void MTitle_vfunc04(UnkVirt_002168C0* o) {
    if (func_002162B0(o) == 3 || func_004CA990() != 0) {
        o->v25();
        o->v26();
        o->v27();
    }
}
/* MTitle_vfunc04 was func_002168C0 (address 0x002168C0); evidence: analysis/naming/names.csv */
