#include "common.h"
extern "C" int func_00164070(void*);
extern "C" int func_00188BF0(int);
extern "C" void func_0016E2C0(int, int);
extern "C" void func_003910E0(void*);
extern "C" void func_00391670(char* s) {
    int h = func_00164070(s);
    if (*(u8*)(s + 0x68) == 0) {
        if (func_00188BF0(h) == 1) {
            func_0016E2C0(h, 0x25);
            *(u8*)(s + 0x68) = 1;
        }
    }
    func_003910E0(s);
}
