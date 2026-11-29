#include "common.h"
extern "C" void func_002C5C30(int, int, int, int);
extern "C" void func_00445610(int a, unsigned n) {
    if (n < 3) func_002C5C30(0x000403A9, 0x10, 1, 0);
    else if (n < 4) func_002C5C30(0x000503A9, 0x10, 1, 0);
    else if (n < 5) func_002C5C30(0x000603A9, 0x10, 1, 0);
    else if (n < 6) func_002C5C30(0x000703A9, 0x10, 1, 0);
    else func_002C5C30(0x000803A9, 0x10, 1, 0);
}
