#include "common.h"
extern "C" int func_00680488();
extern "C" int func_004022D0(int a, unsigned int n) {
    switch (n) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 4;
    case 5: return 5;
    case 6: return func_00680488() % 4 + 1;
    default: return 6;
    }
}
