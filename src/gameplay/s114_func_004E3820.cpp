#include "common.h"
struct T { int k; int p4; int p8; int c; };
extern T* D_00873994;
extern void* D_00872F48;
extern "C" void func_001EE790(void*, int);
extern "C" int func_004E3820() {
    T* t = D_00873994;
    switch (t->k) {
    case 0x6E: case 0x6F: case 0x70: case 0x71: case 0x72: case 0x73:
    case 0x74: case 0x75: case 0x76: case 0x77: case 0x78:
        return t->c++;
    case 0x64:
        func_001EE790(D_00872F48, 1);
        return D_00873994->p8;
    }
    return 0;
}
