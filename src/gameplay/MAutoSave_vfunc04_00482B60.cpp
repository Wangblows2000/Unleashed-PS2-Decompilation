#include "common.h"
class UnkVirt_00482B60 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();

    virtual void v25(); virtual void v26(); virtual void v27();
};
extern "C" s32 func_004821E0(void* p);
extern "C" s32 func_004CA990();
extern "C" s32 func_00462130();
extern "C" void MAutoSave_vfunc04(UnkVirt_00482B60* t) {
    if (func_004821E0(t) != 3 && !func_004CA990() && !func_00462130()) {
        return;
    }
    t->v25();
    t->v26();
    t->v27();
}
/* MAutoSave_vfunc04 was func_00482B60 (address 0x00482B60); evidence: analysis/naming/names.csv */
