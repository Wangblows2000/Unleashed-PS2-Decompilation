#include "common.h"
extern "C" void func_006998B8(u32, int);
extern "C" void func_002C5520(int a, int x) {
    switch (x) {
    case 0: x = 0; break;
    case 1: x = 1; break;
    case 2: x = 2; break;
    case 3: x = 3; break;
    case 4: x = 4; break;
    case -1: x = 0x7F; break;
    }
    func_006998B8(0xA4000000, x);
}
