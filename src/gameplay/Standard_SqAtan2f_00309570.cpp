#include "common.h"
extern "C" int func_00119AD0(void*);
extern "C" int func_0030A6E0(s32*, void*, int);
extern "C" int func_0030A700(f32*, void*, int);
extern "C" void func_00116D90(void*, f32);
extern "C" int sq_throwerror(void*, void*);
extern "C" f32 func_0067B4B8(f32, f32);
extern "C" char D_007D2B70[];
extern "C" int Standard_SqAtan2f(void* p) {
    if (func_00119AD0(p) == 3) {
        s32 i;
        f32 a, b;
        if (func_0030A6E0(&i, p, 2)) a = (f32)i;
        else if (!func_0030A700(&a, p, 2)) goto fail;
        if (func_0030A6E0(&i, p, 3)) b = (f32)i;
        else func_0030A700(&b, p, 3);
        func_00116D90(p, func_0067B4B8(a, b));
        return 1;
    }
fail:
    return sq_throwerror(p, D_007D2B70);
}
/* Standard_SqAtan2f was func_00309570 (address 0x00309570); evidence: analysis/naming/names.csv */
