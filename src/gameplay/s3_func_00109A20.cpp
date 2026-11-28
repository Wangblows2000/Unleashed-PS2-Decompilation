#include "common.h"
extern "C" int D_00872DA4;
extern "C" int*** D_00872D68;
extern "C" void func_000F6260(int*);
extern "C" void func_00109A20() {
    if (D_00872DA4) {
        int** q = *D_00872D68;
        int* a = q ? *q : 0;
        if (a) func_000F6260(a);
    }
}
