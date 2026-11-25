#include "common.h"
struct G { u8 p0[0x5C]; void* unk5C; };
extern "C" G* D_00872D94;
extern "C" void func_00399D10(void* p);
extern "C" void func_00985370(void* s, s32 flag) {
    void* p = D_00872D94->unk5C;
    if (flag) func_00399D10(p);
}
