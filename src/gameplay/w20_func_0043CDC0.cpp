#include "common.h"
// -O0 region: returns the address of the global at 0x008979F0 (TENTATIVE: singleton accessor).
extern "C" u8 D_008979F0[];
extern "C" void* func_0043CDC0() { return D_008979F0; }
