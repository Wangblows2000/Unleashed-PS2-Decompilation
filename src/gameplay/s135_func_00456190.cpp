#include "common.h"
extern "C" char D_007FBAC0[];
extern "C" char D_007FBAC8[];
extern "C" char D_007FBAD8[];
extern "C" char D_007FBAE8[];
extern "C" char D_007FBAF8[];
extern "C" char D_007FBB08[];
extern "C" void* func_0047D8A0();
extern "C" s8 func_0047DAA0(void*);
extern "C" void func_000DCC90(void*, void*);
extern "C" void func_00456190(void* self) {
    switch (func_0047DAA0(func_0047D8A0())) {
    case 0:
        func_000DCC90(self, D_007FBAC0);
        break;
    case 1:
        func_000DCC90(self, D_007FBAC8);
        break;
    case 2:
        func_000DCC90(self, D_007FBAC8);
        break;
    case 3:
        func_000DCC90(self, D_007FBAD8);
        break;
    case 4:
        func_000DCC90(self, D_007FBAE8);
        break;
    case 6:
        func_000DCC90(self, D_007FBAF8);
        break;
    case 5:
        func_000DCC90(self, D_007FBB08);
        break;
    default:
        func_000DCC90(self, D_007FBAC0);
        break;
    }
}
