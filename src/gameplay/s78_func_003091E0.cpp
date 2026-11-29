#include "common.h"
extern "C" int func_00119AD0(void*);
extern "C" int func_0030A6E0(s32*, void*, int);
extern "C" int func_0030A700(f32*, void*, int);
extern "C" void func_00116D90(void*, f32);
extern "C" int func_0011AB80(void*, void*);
extern "C" int func_00688688(f32);
extern "C" int func_0067A730(int);
extern "C" f32 func_00689188(int);
extern "C" char D_007D2C10[];
extern "C" int func_003091E0(void* p) {
    if (func_00119AD0(p) == 2) {
        s32 i;
        f32 f;
        if (func_0030A6E0(&i, p, 2)) {
            func_00116D90(p, func_00689188(func_0067A730(func_00688688((f32)i))));
            return 1;
        }
        if (func_0030A700(&f, p, 2)) {
            func_00116D90(p, func_00689188(func_0067A730(func_00688688(f))));
            return 1;
        }
    }
    return func_0011AB80(p, D_007D2C10);
}
