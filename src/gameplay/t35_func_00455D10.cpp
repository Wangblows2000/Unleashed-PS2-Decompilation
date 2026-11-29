#include "common.h"
extern "C" const u8 D_008721E4 __attribute__((section(".sdata")));
extern "C" void func_00455D50();
extern "C" void func_00455E00();
extern "C" void func_00455D10() {
    if (D_008721E4) {
        func_00455D50();
    } else {
        func_00455E00();
    }
}
