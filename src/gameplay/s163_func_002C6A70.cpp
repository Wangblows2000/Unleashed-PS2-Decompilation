#include "common.h"
extern "C" void func_00699458(int, u32, int);
extern "C" void func_002C6A70(int m) {
    u32 a = 0xA0000000;
    switch (m) {
    case 0: a |= 0x800; break;
    case 1: a |= 0x900; break;
    case 2: a |= 0x2900; break;
    }
    if (a != 0xA0000000) func_00699458(0, a, 0);
}
