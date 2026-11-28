#include "common.h"
extern "C" void func_004E39E0(void* p, int a);
struct S12F { char pad[0x34]; int f34; int f38; };
extern "C" S12F* D_00872F48;
extern "C" void func_004E3300(int* s) {
    if (s[2] > 0) {
        func_004E39E0(s, 1);
        if (D_00872F48->f34 == 0) D_00872F48->f38 = 2;
    } else {
        if (D_00872F48->f34 == 0) D_00872F48->f38 = 1;
    }
}
