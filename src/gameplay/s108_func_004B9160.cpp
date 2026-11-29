#include "common.h"
extern "C" int func_00216E60(void*);
extern "C" void func_00217220(void*);
extern "C" void func_00216E70(void*);
extern "C" int func_000FD610(void*);
extern "C" void func_00223570(void*, void*);
extern "C" void func_000FD190(void*);
extern "C" void func_00222FD0(void*);
extern "C" void func_004BE190();
extern "C" void func_004B9160(char* s) {
    if (func_00216E60(s + 0x2E4)) {
        func_00217220(s + 0x2E4);
        func_00216E70(s + 0x2E4);
        if (func_000FD610(s + 0x2B8)) {
            func_00223570(s + 0x18C, s + 0x2B8);
            func_000FD190(s + 0x2B8);
        }
        func_00222FD0(s + 0x18C);
    }
    if (func_00216E60(s + 0x1CC)) {
        func_00217220(s + 0x1CC);
        func_00216E70(s + 0x1CC);
        if (func_000FD610(s + 0x1A0)) {
            func_00223570(s + 0x17C, s + 0x1A0);
            func_000FD190(s + 0x1A0);
        }
        func_00222FD0(s + 0x17C);
    }
    func_004BE190();
}
