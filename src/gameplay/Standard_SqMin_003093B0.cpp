#include "common.h"
extern "C" int func_00119AD0(void*);
extern "C" int func_0030A6E0(s32*, void*, int);
extern "C" int func_0030A700(f32*, void*, int);
extern "C" void func_00116CB0(void*, s32);
extern "C" void func_00116D90(void*, f32);
extern "C" int sq_throwerror(void*, void*);
extern "C" char D_007D2BD0[];
template <class T> static inline const T& mx(const T& a, const T& b) { return (a < b) ? b : a; }
template <class T> static inline const T& mn(const T& a, const T& b) { return (b < a) ? b : a; }
extern "C" int Standard_SqMin(void* p) {
    if (func_00119AD0(p) == 3) {
        s32 a, b;
        f32 fa, fb;
        if (func_0030A6E0(&a, p, 2) && func_0030A6E0(&b, p, 3)) {
            func_00116CB0(p, mn(a, b));
            return 1;
        }
        if (func_0030A700(&fa, p, 2) && func_0030A700(&fb, p, 3)) {
            func_00116D90(p, mn(fa, fb));
            return 1;
        }
    }
    return sq_throwerror(p, D_007D2BD0);
}
/* Standard_SqMin was func_003093B0 (address 0x003093B0); evidence: analysis/naming/names.csv */
