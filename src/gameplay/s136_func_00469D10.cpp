#include "common.h"
extern "C" char D_007FCC68[];
extern "C" char D_007FCC78[];
extern "C" char D_007FCC80[];
extern "C" char D_007FCC88[];
extern "C" char D_007FCBA8[];
extern f32 D_00872358;
extern f32 D_0087235C;
extern "C" void* func_00364F90();
extern "C" int func_00367270(void*, int);
extern "C" int func_0046DA20(void*);
extern "C" void func_00681230(char*, char*, char*, ...);
extern "C" int func_002173B0(void*, char*);
extern "C" int func_00217440(void*, void*, void*);
extern "C" int func_00469D10(char* t0) {
    char buf[0x28];
    unsigned i = 0;
    char* t = t0;
    goto test1;
body1:
    if (func_00367270(func_00364F90(), i + 3)) {
        if (!(u8)func_0046DA20(t)) {
            func_00681230(buf, D_007FCC68, D_007FCC78, i + 0x41);
        } else {
            func_00681230(buf, D_007FCC68, D_007FCC80, i + 0x41);
        }
        if (!func_002173B0(t + 0x24C, buf)) {
            if (func_00217440(t + 0x24C, buf, D_007FCBA8)) return 0;
        }
    }
    i++;
test1:
    if (i < 6) goto body1;
    {
        f32 af[2];
        af[0] = D_00872358;
        af[1] = D_0087235C;
        i = 0;
        goto test2;
    body2:
        if (func_00217440(t + 0x24C, D_007FCC88, ((char**)af)[i])) return 1;
        i++;
    test2:
        if (i < 2) goto body2;
    }
    return 0;
}
