#include "common.h"
extern "C" int func_00119AD0(void*);
extern "C" int func_0030A6E0(s32*, void*, int);
extern "C" int func_0030A700(f32*, void*, int);
extern "C" void func_00116D90(void*, f32);
extern "C" int sq_throwerror(void*, void*);
extern "C" f32 sqrtf(f32);
extern "C" char D_007D2BA0[];
extern "C" int Standard_SqSqrtf(void* p) {
    if (func_00119AD0(p) == 2) {
        s32 i;
        f32 f;
        if (func_0030A6E0(&i, p, 2)) {
            func_00116D90(p, sqrtf((f32)i));
            return 1;
        }
        if (func_0030A700(&f, p, 2)) {
            func_00116D90(p, sqrtf(f));
            return 1;
        }
    }
    return sq_throwerror(p, D_007D2BA0);
}
/* Standard_SqSqrtf was func_003094B0 (address 0x003094B0); evidence: analysis/naming/names.csv */
