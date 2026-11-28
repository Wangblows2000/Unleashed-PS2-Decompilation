#include "common.h"
extern "C" u8 D_00872C98;
extern "C" char D_00872C90[8];
extern "C" void func_000D6480(char c) {
    D_00872C98++;
    D_00872C90[D_00872C98] = c;
}
