#include "common.h"
extern "C" int func_00119AD0(void*);
extern "C" int func_0030A6E0(s32*, void*, int);
extern "C" int func_0030A700(f32*, void*, int);
extern "C" void func_00116D90(void*, f32);
extern "C" int sq_throwerror(void*, void*);
extern "C" f32 func_0067B4A0(f32);
extern "C" char D_007D2AE0[];
extern "C" int Standard_SqAsinf(void* p) {
    if (func_00119AD0(p) == 2) {
        s32 i;
        f32 f;
        if (func_0030A6E0(&i, p, 2)) {
            func_00116D90(p, func_0067B4A0((f32)i));
            return 1;
        }
        if (func_0030A700(&f, p, 2)) {
            if (f > 1.0f) f = 1.0f;
            if (f < -1.0f) f = -1.0f;
            func_00116D90(p, func_0067B4A0(f));
            return 1;
        }
    }
    return sq_throwerror(p, D_007D2AE0);
}
/* Standard_SqAsinf was func_00309820 (address 0x00309820); evidence: analysis/naming/names.csv */
