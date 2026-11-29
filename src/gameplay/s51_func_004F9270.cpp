#include "common.h"
extern "C" void func_0068B7A8();
extern "C" void func_004F9340(void*, int, int);
extern "C" void func_004F9430(void*, int, int, int, int);
extern u8 D_00873A00;
extern "C" void func_004F9270(char* s) {
    if (!D_00873A00) {
        func_0068B7A8();
        int i = 0;
        do {
            char* e = s + (i << 4);
            func_004F9340(s, i, 0);
            func_004F9430(s, 1, 1, 1, 1);
            i++;
            e[0x34C] = 0;
        } while (i < 2);
        func_004F9340(s, 0, 0);
        D_00873A00 = 1;
    }
}
