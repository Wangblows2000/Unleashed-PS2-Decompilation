#include "common.h"
extern u16 D_00873338;
extern u16 D_00873330;
extern "C" void func_00324CF0(void);
extern "C" void func_00324D00(void);
extern "C" void func_00324D10(void);
extern "C" void func_00324D20(void);
extern "C" void func_00324AA0(void) {
    if (D_00873338 & 2) func_00324CF0();
    if (D_00873338 & 4) func_00324D00();
    if (D_00873338 & 8) func_00324D10();
    if (D_00873338 & 0x10) func_00324D20();
    D_00873330 = 0;
    D_00873338 = 0;
}
