#include "common.h"
extern "C" u32 D_00872CBC;
extern "C" void func_005267A0();
extern "C" void func_00525EC0();
extern "C" void func_000DF240() { u32 x = D_00872CBC & 0x10000000; switch (x) { case 0: func_005267A0(); break; case 0x10000000: func_00525EC0(); break; default: break; } D_00872CBC = 0; }
