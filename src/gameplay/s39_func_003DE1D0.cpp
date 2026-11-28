#include "common.h"
extern "C" char D_007F4A68[], D_007F4A78[], D_007F48A0[], D_007F48C0[];
extern "C" u8 D_00873560;
extern "C" void func_003DE040(void*, char*);
extern "C" void func_003DD790(void*);
extern "C" void func_003DD8C0(void*, char*);
extern "C" void func_003DDC80(void*);
extern "C" void func_003DE1D0(void* s) {
    func_003DE040(s, D_007F4A68);
    func_003DE040(s, D_007F4A78);
    func_003DD790(s);
    func_003DD8C0(s, D_007F48A0);
    if (D_00873560) func_003DD8C0(s, D_007F48C0);
    func_003DDC80(s);
}
