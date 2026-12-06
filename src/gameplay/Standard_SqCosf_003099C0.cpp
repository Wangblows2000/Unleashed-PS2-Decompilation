#include "common.h"
extern "C" int func_00119AD0(void*);
extern "C" int func_0030A6E0(s32*, void*, int);
extern "C" int func_0030A700(f32*, void*, int);
extern "C" void func_00116D90(void*, f32);
extern "C" int sq_throwerror(void*, void*);
extern "C" f32 func_0067AFC8(f32);
extern "C" char D_007D2A80[];
extern "C" int Standard_SqCosf(void* p) {
    if (func_00119AD0(p) == 2) {
        s32 i;
        f32 f;
        if (func_0030A6E0(&i, p, 2)) {
            func_00116D90(p, func_0067AFC8((f32)i));
            return 1;
        }
        if (func_0030A700(&f, p, 2)) {
            func_00116D90(p, func_0067AFC8(f));
            return 1;
        }
    }
    return sq_throwerror(p, D_007D2A80);
}
/* Standard_SqCosf was func_003099C0 (address 0x003099C0); evidence: analysis/naming/names.csv */
