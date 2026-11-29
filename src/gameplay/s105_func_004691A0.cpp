#include "common.h"
extern "C" s32 func_0046A340(void);
extern "C" void* func_00364F90(void);
extern "C" void func_00365470(void* a, s32 b);
extern "C" void func_004691A0(void) {
    s32 i = func_0046A340();
    if (i < 0) return;
    switch (i) {
    case 0: func_00365470(func_00364F90(), 0x18); break;
    case 1: func_00365470(func_00364F90(), 0x19); break;
    case 2: func_00365470(func_00364F90(), 0x1A); break;
    case 3: func_00365470(func_00364F90(), 0x1B); break;
    case 4: func_00365470(func_00364F90(), 0x1C); break;
    case 5: func_00365470(func_00364F90(), 0x1D); break;
    }
}
