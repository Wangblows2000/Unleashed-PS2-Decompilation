#include "common.h"
class UnkVirt_004A4FE0 { public:
virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); };
extern "C" int func_004A4D00(UnkVirt_004A4FE0*);
extern "C" int func_004CA990();
extern "C" void MCredit_vfunc04(UnkVirt_004A4FE0* self) {
    if (func_004A4D00(self) == 2 || func_004CA990()) {
        self->v18();
        self->v19();
        self->v20();
    }
}
/* MCredit_vfunc04 was func_004A4FE0 (address 0x004A4FE0); evidence: analysis/naming/names.csv */
