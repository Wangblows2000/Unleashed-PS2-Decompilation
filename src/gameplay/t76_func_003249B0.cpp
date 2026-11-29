#include "common.h"
extern "C" u16 D_00873338;
extern "C" u16 D_00873330;
extern "C" u16 D_007D4640[];
extern "C" void func_00324CF0();
extern "C" void func_00324D00();
extern "C" void func_00324D10();
extern "C" void func_00324D20();
extern "C" void func_003249B0(s32 id) {
    D_00873338 &= (u16)~(1 << (u16)id);
    if (id == 1) func_00324CF0();
    if (id == 2) func_00324D00();
    if (id == 3) func_00324D10();
    if (id == 4) func_00324D20();
    D_00873330 = 0;
    if (D_00873338 != 0) {
        for (u16 i = 0; i < 7; i++) {
            if (D_00873338 & (1 << i)) {
                D_00873330 = D_00873330 | D_007D4640[i];
            }
        }
    }
}
